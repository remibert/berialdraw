"""Standalone BerialDraw application that saves a YouTube transcript to Downloads."""
# pyright: reportUndefinedVariable=false
import sys
from pathlib import Path

# Add the Python delivery root when this file is started as a script.
if __package__ in (None, ""):
	python_root = str(Path(__file__).resolve().parent.parent)
	if python_root not in sys.path:
		sys.path.insert(0, python_root)

import json
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path as FilePath
import os.path

from pyberialdraw import *


class YouTubeTranscriptApp:
	"""Download YouTube transcripts from a small BerialDraw window."""

	def __init__(self):
		device = DeviceScreen("Transcription YouTube") 
		UIManager.init(
			device,
			width=920,
			height=1200,
			type=Framebuf.ARGB8888,
			scale=2,
			root_dir=str("../resources;./resources;zip://resources.zip/resources"),
			window_mode=WindowMode.RESIZABLE)

		self._process = None
		self._result_path = None
		self.build_ui()

	@staticmethod
	def get_video_info(url):
		"""Return the video identifier and title for a YouTube URL."""
		from yt_dlp import YoutubeDL
		options = { "quiet": True, "skip_download": True }
		with YoutubeDL(options) as youtube:
			info = youtube.extract_info(url, download=False)
		return info["id"], info["title"]

	@staticmethod
	def get_transcript(video_id):
		"""Fetch a French transcript, falling back to any available language."""
		from youtube_transcript_api import YouTubeTranscriptApi
		api = YouTubeTranscriptApi()
		try:
			transcript = api.fetch(video_id, languages=["fr"])
		except Exception:
			transcript = api.fetch(video_id)
		return "\n".join(part.text for part in transcript)

	@staticmethod
	def sanitize_filename(name):
		"""Replace characters that cannot safely appear in a filename."""
		filename = re.sub(r'[<>:"/\\|?*\x00-\x1f]', "_", name).strip(" .")
		return filename or "transcription"

	def build_ui(self):
		"""Construct the transcript downloader window and its controls."""
		self.window = Window()
		column = Column(self.window)

		label = Label(column)
		label.text = "URL YouTube :"
		label.text_align = Align.ALIGN_LEFT

		self.url_field = Edit(column)
		self.url_field.place_holder = "https://www.youtube.com/watch?v=..."
		self.url_field.max_columns = 1000
		self.url_field.on_focus = self._on_url_focus
		self.url_field.focused = True
		self.url_field.select_all()

		self.button = Button(column)
		self.button.text = "Extraire"
		self.button.on_click = self.start_extraction

		self.status = Label(column)
		self.status.text = ""
		self.status.text_align = Align.ALIGN_LEFT

		self.output_field = Edit(column)
		self.output_field.typing_mode = TypingMode.READ_ONLY
		self.output_field.extend = Extend.EXTEND_ALL
		self.output_field.max_columns = 200
		self.output_field.max_lines = 200
		self.output_field.text = ""

		self.timer = Timer(self.window)
		self.timer.interval = 100
		self.timer.recurring = True
		self.timer.on_timeout = self.poll_result

	def _on_url_focus(self, _widget, event):
		"""Select the current URL whenever the input field receives focus."""
		if event.focused():
			self.url_field.select_all()

	def start_extraction(self, widget, event):
		"""Start extraction in a worker and poll for its result on the UI thread."""
		if self.button.enabled:
			url = self.url_field.text.strip()
			if url:
				self.button.pressable = False
				self.button.enabled = False
				self.status.text = "Extraction en cours..."
				self.output_field.text = ""

				# A separate process does not depend on the GIL held by the native main loop
				handle, self._result_path = tempfile.mkstemp(suffix=".json")
				os.close(handle)
				self._process = subprocess.Popen(
					[sys.executable, os.path.abspath(__file__), "--worker", url, self._result_path],
					stdout=subprocess.DEVNULL,
					stderr=subprocess.DEVNULL,
				)
				self.timer.start()
			else:
				message = "Veuillez saisir une URL YouTube."
				self.status.text = message

	@classmethod
	def download_transcript(cls, url, result_path):
		"""Fetch and save the transcript, then write the outcome as JSON (worker process)."""
		try:
			video_id, title = cls.get_video_info(url)
			text = cls.get_transcript(video_id)

			downloads = FilePath.home() / "Downloads"
			downloads.mkdir(parents=True, exist_ok=True)
			output = downloads / f"{cls.sanitize_filename(title)}.txt"
			output.write_text(text, encoding="utf-8")
			outcome = {"ok": True, "text": text, "output": str(output)}
		except Exception as error:
			message = str(error).strip() or error.__class__.__name__
			outcome = {"ok": False, "message": message}

		with open(result_path, "w", encoding="utf-8") as file:
			json.dump(outcome, file)

	def read_outcome(self):
		"""Return the worker outcome as (success, text, output) or (False, message, None)."""
		try:
			with open(self._result_path, encoding="utf-8") as file:
				data = json.load(file)
			if data["ok"]:
				result = (True, data["text"], data["output"])
			else:
				result = (False, data["message"], None)
		except Exception:
			result = (False, f"Le processus s'est terminé avec le code {self._process.returncode}.", None)
		finally:
			try:
				os.remove(self._result_path)
			except OSError:
				pass
		return result

	def poll_result(self, widget, event):
		"""Apply a completed worker result on the UI thread."""
		result = None
		if self._process is not None and self._process.poll() is not None:
			result = self.read_outcome()

		if result is not None:
			self._process = None
			self.timer.stop()
			self.button.enabled = True
			self.button.pressable = True
			self.button.text = "Extraire"

			if result[0]:
				text = result[1]
				output = result[2]
				self.status.text = os.path.split(output)[1]
				self.output_field.text = text
			else:
				message = result[1]
				self.status.text = f"Erreur : {message[:120]}"
				self.output_field.text = f"Erreur : {message}"

	def run(self):
		"""Run the UI and release BerialDraw resources when it closes."""
		try:
			UIManager.desktop().mainloop()
		finally:
			if self.timer.is_running():
				self.timer.stop()
			if self._process is not None:
				self._process.kill()
			UIManager.deinit()

if __name__ == "__main__":
	if len(sys.argv) == 4 and sys.argv[1] == "--worker":
		YouTubeTranscriptApp.download_transcript(sys.argv[2], sys.argv[3])
	else:
		YouTubeTranscriptApp().run()
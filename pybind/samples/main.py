"""Python port of samples/main.cpp"""
import sys
from pathlib import Path

# Add the Python delivery root when this file is started as a script.
if __package__ in (None, ""):
	python_root = str(Path(__file__).resolve().parent.parent)
	if python_root not in sys.path:
		sys.path.insert(0, python_root)

from pyberialdraw import *
from samples.samples import sample_icon_menu, sample_menu

ZOOM = 2
SCREEN_WIDTH = int(480 * ZOOM)
SCREEN_HEIGHT = int(480 * ZOOM)


def main():
	# Initializes the UI manager with a new DeviceScreen named "Samples BerialDraw",
	# setting the screen width, height, pixel format, and zoom size
	# IMPORTANT: Keep device reference to prevent garbage collection
	device = DeviceScreen("Samples BerialDraw")
	UIManager.init(device, 
			width=SCREEN_WIDTH, 
			height=SCREEN_HEIGHT,
			type=Framebuf.ARGB8888, 
			scale=ZOOM, 
			root_dir="../resources;./resources;zip://resources.zip/resources",
			window_mode=WindowMode.RESIZABLE)
	# device.position = (1400 + 480 + 480 + 300, 1100)

	# Starts the user event logger, useful if you want to script user interface tests
	# UIManager.notifier().log()

	# Execute menu with all samples
	sample_icon_menu()
	sample_menu()

	# Terminates use of the library, destroys all objects and frees the allocated memory
	UIManager.deinit()


if __name__ == "__main__":
	main()

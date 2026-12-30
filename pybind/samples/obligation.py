"""Standalone BerialDraw calculator for a bond's yield to maturity."""
# pyright: reportMissingImports=false, reportUndefinedVariable=false
import sys
from pathlib import Path

# Add the Python delivery root when this file is started as a script.
if __package__ in (None, ""):
	python_root = str(Path(__file__).resolve().parent.parent)
	if python_root not in sys.path:
		sys.path.insert(0, python_root)

from calendar import monthrange
from datetime import date as FinanceDate
import math
from pathlib import Path as FilePath

from pyberialdraw import *


COUPON_FREQUENCIES = (
	("Annuel", 12),
	("Trimestriel", 3),
	("Semestriel", 6),
	("Mensuel", 1),
)


def coupon_date_from_maturity(final_coupon_date, frequency_months, periods_before):
	"""Return a coupon date by stepping backward from maturity's anchored day."""
	total_month = (final_coupon_date.year - 1) * 12 + final_coupon_date.month - 1
	total_month -= frequency_months * periods_before
	year_index, month_index = divmod(total_month, 12)
	year = year_index + 1
	month = month_index + 1
	if year < 1:
		raise ValueError("La fréquence crée une date de coupon hors calendrier.")
	day = min(final_coupon_date.day, monthrange(year, month)[1])
	return FinanceDate(year, month, day)


def coupon_period_dates(final_coupon_date, frequency_months, settlement_date):
	"""Find the coupon dates surrounding settlement, counting backward from maturity."""
	if final_coupon_date <= settlement_date:
		raise ValueError("La date d'échéance doit être après la date de règlement.")
	periods_before = 0
	next_coupon_date = final_coupon_date
	previous_coupon_date = coupon_date_from_maturity(final_coupon_date, frequency_months, 1)
	while previous_coupon_date > settlement_date:
		periods_before += 1
		next_coupon_date = previous_coupon_date
		previous_coupon_date = coupon_date_from_maturity(
			final_coupon_date, frequency_months, periods_before + 1)
	return previous_coupon_date, next_coupon_date


def coupon_accrued_interest(final_coupon_date, annual_coupon_amount, frequency_months,
							settlement_date):
	"""Calculate accrued interest with Actual/Actual for the current coupon period."""
	previous_coupon_date, next_coupon_date = coupon_period_dates(
		final_coupon_date, frequency_months, settlement_date)
	period_days = (next_coupon_date - previous_coupon_date).days
	elapsed_days = (settlement_date - previous_coupon_date).days
	payments_per_year = 12 // frequency_months
	period_coupon = annual_coupon_amount / payments_per_year
	return period_coupon * elapsed_days / period_days, next_coupon_date


def yield_to_maturity(clean_price, final_coupon_date, annual_coupon_amount,
					  frequency_months, nominal=100.0, settlement_date=None):
	"""Calculate annual-compounded yield from clean price and Actual/Actual accrued interest."""
	settlement = settlement_date or FinanceDate.today()
	if clean_price <= 0:
		raise ValueError("Le prix hors coupon couru doit être supérieur à zéro.")
	if nominal <= 0:
		raise ValueError("Le nominal doit être supérieur à zéro.")
	if annual_coupon_amount < 0:
		raise ValueError("Le coupon ne peut pas être négatif.")
	if frequency_months not in (1, 3, 6, 12):
		raise ValueError("La fréquence de coupon n'est pas valide.")
	accrued_interest, _ = coupon_accrued_interest(
		final_coupon_date, annual_coupon_amount, frequency_months, settlement)
	dirty_price = clean_price + accrued_interest
	cashflows = []
	payments_per_year = 12 // frequency_months
	period_coupon = annual_coupon_amount / payments_per_year
	periods_before = 0
	while True:
		flow_date = coupon_date_from_maturity(
			final_coupon_date, frequency_months, periods_before)
		if flow_date <= settlement:
			break
		amount = period_coupon + (nominal if flow_date == final_coupon_date else 0.0)
		cashflows.append((flow_date, amount))
		periods_before += 1

	def present_value(rate):
		if rate <= -1.0:
			return math.inf
		total = 0.0
		for flow_date, amount in cashflows:
			time_years = (flow_date - settlement).days / 365.25
			exponent = -time_years * math.log1p(rate)
			if exponent > 709:
				return math.inf
			if exponent < -745:
				continue
			total += amount * math.exp(exponent)
		return total

	low = -0.5
	while present_value(low) < dirty_price and low > -0.999999:
		low = (low - 1.0) / 2.0
	if present_value(low) < dirty_price:
		raise ValueError("Le rendement est inférieur à la limite numérique de calcul.")

	high = 1.0
	while present_value(high) > dirty_price and high < 1_000_000.0:
		high = high * 2.0 + 1.0
	if present_value(high) > dirty_price:
		raise ValueError("Impossible d'encadrer le rendement pour ces données.")

	for _ in range(200):
		middle = (low + high) / 2.0
		if present_value(middle) > dirty_price:
			low = middle
		else:
			high = middle
	return (low + high) / 2.0


class ObligationApp:
	"""Interactive bond yield calculator with calendar-based coupon dates."""

	def __init__(self):
		device = DeviceScreen("Rendement à l'échéance")
		UIManager.init(
			device,
			width=600,
			height=1000,
			type=Framebuf.ARGB8888,
			scale=2,
			root_dir=str("../resources;./resources;zip://resources.zip/resources"),
			window_mode=WindowMode.RESIZABLE,
		)

		self.final_coupon_date = FinanceDate(2030, 4, 15)
		self.build_ui()

	def _add_amount_field(self, parent, title, initial_value):
		field_column = Column(parent)

		label = Label(field_column)
		label.text = title
		label.text_align = Align.ALIGN_LEFT

		edit = Edit(field_column)
		edit.text = initial_value
		edit.size = (250, 48)
		edit.max_columns = 24
		edit.on_text_changed = self._on_amount_changed
		return edit

	def build_ui(self):
		"""Build the calculator form and date selection controls."""
		self.window = Window()
		self.window.color = Color.WHITE
		root = Column(self.window)
		root.align = Align.ALIGN_TOP_LEFT

		scroll = ScrollView(root)
		scroll.scroll_direction = ScrollDirection.SCROLL_VERTICAL
		scroll.extend = Extend.EXTEND_ALL
		content = Column(scroll)
		content.align = Align.ALIGN_TOP_LEFT

		fields_row = Row(content)
		self.coupon_input = self._add_amount_field(fields_row, "Coupon", "4")
		self.price_input = self._add_amount_field(fields_row, "Prix", "102.55")
		frequency_column = Column(fields_row)
		frequency_label = Label(frequency_column)
		frequency_label.text = "Fréquence"
		frequency_label.text_align = Align.ALIGN_LEFT
		self.frequency_combo = Combo(frequency_column)
		self.frequency_combo.editable = False
		self.frequency_combo.size = (250, 48)
		self.frequency_combo.append([frequency[0] for frequency in COUPON_FREQUENCIES])
		self.frequency_combo.select(0)
		self.frequency_combo.on_selection_changed = self._on_frequency_changed

		date_title = Label(content)
		date_title.text = "Échéance"
		date_title.text_align = Align.ALIGN_LEFT
		date_title.align = Align.ALIGN_LEFT

		self.final_coupon_entry = DateEntry(content)
		self.final_coupon_entry.format = "DD/MM/YYYY"
		self.final_coupon_entry.date = CalendarDate(
			self.final_coupon_date.year, self.final_coupon_date.month, self.final_coupon_date.day)
		self.final_coupon_entry.size = (250, 48)
		self.final_coupon_entry.align = Align.ALIGN_LEFT
		self.final_coupon_entry.on_date_changed = self._on_date_changed

		self.next_coupon_preview = Label(content)
		self.next_coupon_preview.font_size = (16, 18)
		self.next_coupon_preview.text_align = Align.ALIGN_LEFT
		self.next_coupon_preview.align = Align.ALIGN_LEFT
		self.maturity_years_label = Label(content)
		self.maturity_years_label.font_size = (16, 18)
		self.maturity_years_label.text_align = Align.ALIGN_LEFT
		self.maturity_years_label.align = Align.ALIGN_LEFT

		self.result = Label(content)
		self.result.text = "YTM : —"
		self.result.font_size = (18, 20)
		self.result.text_align = Align.ALIGN_LEFT
		self.result.align = Align.ALIGN_LEFT

		self.accrued_interest_label = Label(content)
		self.accrued_interest_label.text = "Coupon couru : —"
		self.accrued_interest_label.font_size = (16, 18)
		self.accrued_interest_label.text_align = Align.ALIGN_LEFT
		self.accrued_interest_label.align = Align.ALIGN_LEFT

		self.dirty_price_label = Label(content)
		self.dirty_price_label.text = "Prix payé : —"
		self.dirty_price_label.font_size = (16, 18)
		self.dirty_price_label.text_align = Align.ALIGN_LEFT
		self.dirty_price_label.align = Align.ALIGN_LEFT

		self.status = Label(content)
		self.status.text = ""
		self.status.font_size = (16, 18)
		self.status.text_align = Align.ALIGN_LEFT
		self.status.align = Align.ALIGN_LEFT

		self._refresh_next_coupon_preview()
		self._update_result()

	def _on_amount_changed(self, _widget, _event):
		"""Recalculate immediately when either amount changes."""
		self._update_result()

	def _on_frequency_changed(self, _widget, _event):
		"""Refresh the derived next coupon when payment frequency changes."""
		self._refresh_next_coupon_preview()
		self._update_result()

	def _frequency_months(self):
		"""Return the selected coupon interval in months."""
		index = self.frequency_combo.selected_index
		if index < 0 or index >= len(COUPON_FREQUENCIES):
			return COUPON_FREQUENCIES[0][1]
		return COUPON_FREQUENCIES[index][1]

	def _on_date_changed(self, _widget, event):
		"""Store the chosen maturity date in the active date field."""
		selected = event.date
		selected_date = FinanceDate(selected.year, selected.month, selected.day)
		self.final_coupon_date = selected_date
		self._refresh_next_coupon_preview()
		self._update_result()

	def _refresh_next_coupon_preview(self):
		"""Display the next coupon date derived from maturity and frequency."""
		try:
			_, next_coupon_date = coupon_period_dates(
				self.final_coupon_date, self._frequency_months(), FinanceDate.today())
		except ValueError as error:
			self.next_coupon_preview.text = str(error)
			self.maturity_years_label.text = ""
		else:
			years_to_maturity = (self.final_coupon_date - FinanceDate.today()).days / 365.25
			self.next_coupon_preview.text = f"Prochain coupon : {next_coupon_date:%Y-%m-%d}"
			self.maturity_years_label.text = f"Durée restante : {years_to_maturity:.2f} ans"

	@staticmethod
	def _parse_amount(edit, title):
		"""Read a positive decimal amount, accepting either comma or period."""
		value_text = edit.text.strip().replace(",", ".")
		try:
			value = float(value_text)
		except ValueError as error:
			raise ValueError(f"Valeur invalide pour « {title} ». Utilisez un nombre.") from error
		if not math.isfinite(value):
			raise ValueError(f"Valeur invalide pour « {title} ».")
		return value

	def _update_result(self):
		"""Recalculate and display the yield whenever an input changes."""
		try:
			annual_coupon_amount = self._parse_amount(self.coupon_input, "coupon annuel")
			clean_price = self._parse_amount(self.price_input, "prix clean")
			settlement_date = FinanceDate.today()
			frequency_months = self._frequency_months()
			accrued_interest, next_coupon_date = coupon_accrued_interest(
				self.final_coupon_date, annual_coupon_amount, frequency_months, settlement_date)
			yield_rate = yield_to_maturity(
				clean_price=clean_price,
				final_coupon_date=self.final_coupon_date,
				annual_coupon_amount=annual_coupon_amount,
				frequency_months=frequency_months,
				settlement_date=settlement_date,
			)
		except (ValueError, OverflowError) as error:
			self.result.text = "Rendement échéance : —"
			self.accrued_interest_label.text = "Coupon couru : —"
			self.dirty_price_label.text = "Prix payé : —"
			self.status.text = str(error)
		else:
			self.result.text = f"Rendement échéance : {yield_rate:.2%}"
			dirty_price = clean_price + accrued_interest
			self.accrued_interest_label.text = f"Coupon couru : {accrued_interest:.2f}"
			self.dirty_price_label.text = f"Prix payé : {dirty_price:.2f}"
			self.status.text = ""

	def run(self):
		"""Run the application and release the BerialDraw UI resources."""
		try:
			UIManager.desktop().mainloop()
		finally:
			UIManager.deinit()


if __name__ == "__main__":
	ObligationApp().run()

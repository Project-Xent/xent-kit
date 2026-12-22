#include "xtk_internal.h"

#include <string.h>

static void const *picker_dup_array(XtkUi *ui, void const *src, int32_t count, size_t elem) {
	if (!src || count <= 0) return NULL;
	size_t bytes = ( size_t ) count * elem;
	void  *dst   = xtk_arena_alloc(xtk_ui_arena(ui), bytes);
	if (!dst) {
		xtk_ui_fail(ui);
		return NULL;
	}
	memcpy(dst, src, bytes);
	return dst;
}

XtkEl *xtk_date_picker(XtkUi *ui, XtkDatePickerDesc desc) {
	XtkEl *el = xtk_el_new(ui, XTK_CTRL_DATEPICKER, NULL);
	if (!el) return NULL;
	desc.header       = xtk_strdup(ui, desc.header);
	desc.day_format   = xtk_strdup(ui, desc.day_format);
	desc.month_format = xtk_strdup(ui, desc.month_format);
	desc.year_format  = xtk_strdup(ui, desc.year_format);
	desc.calendar_id  = xtk_strdup(ui, desc.calendar_id);
	return XTK_EL_STORE(el, desc) ? el : NULL;
}

XtkEl *xtk_time_picker(XtkUi *ui, XtkTimePickerDesc desc) {
	XtkEl *el = xtk_el_new(ui, XTK_CTRL_TIMEPICKER, NULL);
	if (!el) return NULL;
	desc.header = xtk_strdup(ui, desc.header);
	return XTK_EL_STORE(el, desc) ? el : NULL;
}

XtkEl *xtk_calendar_view(XtkUi *ui, XtkCalendarDesc desc) {
	XtkEl *el = xtk_el_new(ui, XTK_CTRL_CALENDAR, NULL);
	if (!el) return NULL;
	desc.day_of_week_format = xtk_strdup(ui, desc.day_of_week_format);
	desc.dates              = picker_dup_array(ui, desc.dates, desc.ndate, sizeof(*desc.dates));
	if (!desc.dates) desc.ndate = 0;
	desc.blackout_dates = picker_dup_array(ui, desc.blackout_dates, desc.nblackout, sizeof(*desc.blackout_dates));
	if (!desc.blackout_dates) desc.nblackout = 0;
	desc.densities = picker_dup_array(ui, desc.densities, desc.ndensity, sizeof(*desc.densities));
	if (!desc.densities) desc.ndensity = 0;
	return XTK_EL_STORE(el, desc) ? el : NULL;
}

XtkEl *xtk_color_picker(XtkUi *ui, XtkColorPickerDesc desc) {
	XtkEl *el = xtk_el_new(ui, XTK_CTRL_COLORPICKER, NULL);
	return el && XTK_EL_STORE(el, desc) ? el : NULL;
}

#include "xtk_encode.h"
#include "xtk_field.h"
#include "../xtk_internal.h"
#include <xtk/xtk_alloc.h>
#include <xtk/xtk_catalog.h>

#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

typedef struct FieldAt {
	XtkPropertyId id;
	size_t        at;
} FieldAt;

#define AT(type, base, field) (*( type const * ) (( char const * ) (base) + (field).at))

static FieldAt const kAutoText [] = {
  {XTK_PROP_A11Y_NAME,          offsetof(XtkAutomation, name)         },
  {XTK_PROP_A11Y_ID,            offsetof(XtkAutomation, id)           },
  {XTK_PROP_A11Y_HELP,          offsetof(XtkAutomation, help)         },
  {XTK_PROP_A11Y_DESCRIPTION,   offsetof(XtkAutomation, description)  },
  {XTK_PROP_A11Y_ITEM_STATUS,   offsetof(XtkAutomation, item_status)  },
  {XTK_PROP_A11Y_ITEM_TYPE,     offsetof(XtkAutomation, item_type)    },
  {XTK_PROP_A11Y_CONTROL_TYPE,  offsetof(XtkAutomation, control_type) },
  {XTK_PROP_A11Y_ACCELERATOR,   offsetof(XtkAutomation, accelerator)  },
  {XTK_PROP_A11Y_ACCESS_KEY,    offsetof(XtkAutomation, access_key)   },
  {XTK_PROP_A11Y_LANDMARK_NAME, offsetof(XtkAutomation, landmark_name)},
  {XTK_PROP_A11Y_LABELED_BY,    offsetof(XtkAutomation, labeled_by)   },
  {XTK_PROP_A11Y_DESCRIBED_BY,  offsetof(XtkAutomation, described_by) },
  {XTK_PROP_A11Y_FLOWS_TO,      offsetof(XtkAutomation, flows_to)     },
  {XTK_PROP_A11Y_FLOWS_FROM,    offsetof(XtkAutomation, flows_from)   },
  {XTK_PROP_A11Y_CONTROLLED,    offsetof(XtkAutomation, controls)     },
};
static FieldAt const kAutoEnum [] = {
  {XTK_PROP_A11Y_LANDMARK, offsetof(XtkAutomation, landmark)},
  {XTK_PROP_A11Y_LIVE,     offsetof(XtkAutomation, live)    },
  {XTK_PROP_A11Y_HEADING,  offsetof(XtkAutomation, heading) },
  {XTK_PROP_A11Y_VIEW,     offsetof(XtkAutomation, view)    },
};
static FieldAt const kAutoFlag [] = {
  {XTK_PROP_A11Y_REQUIRED,   offsetof(XtkAutomation, required)  },
  {XTK_PROP_A11Y_DATA_VALID, offsetof(XtkAutomation, invalid)   },
  {XTK_PROP_A11Y_PERIPHERAL, offsetof(XtkAutomation, peripheral)},
  {XTK_PROP_A11Y_DIALOG,     offsetof(XtkAutomation, dialog)    },
};
static FieldAt const kAutoInt [] = {
  {XTK_PROP_A11Y_POSITION, offsetof(XtkAutomation, position)},
  {XTK_PROP_A11Y_SIZE,     offsetof(XtkAutomation, size)    },
  {XTK_PROP_A11Y_LEVEL,    offsetof(XtkAutomation, level)   },
  {XTK_PROP_A11Y_CULTURE,  offsetof(XtkAutomation, culture) },
};


#define SET(field) set_field(batch, target, field)

static bool set_field(XtkBatch *batch, XtkNodeRef target, XtkField field) {
	return xtk_fields_emit(batch, target, &field, 1u);
}

static XtkField f_icon(char const *icon) { return f_if(icon, f_string(XTK_PROP_ICON, icon)); }

static XtkField f_click_mode(XtkClickMode mode) {
	return f_if(mode != XTK_CLICK_RELEASE, f_enum(XTK_PROP_CLICK_MODE, mode));
}

static XtkField f_axis(bool vertical) {
	return f_enum(XTK_PROP_ORIENTATION, vertical ? XTK_STACK_COLUMN : XTK_STACK_ROW);
}

static XtkField f_offset(XtkPropertyId id, float at, XtkMsg scroll) {
	return f_if(!isnan(at) && (scroll.tag != 0 || at != 0.0f), f_f32(id, at));
}

static XtkField f_ranges(XtkSelRange const *ranges, int count) {
	return f_if(count > 0, f_bytes(XTK_PROP_SELECTED_RANGES, ranges, sizeof(*ranges) * ( size_t ) count));
}

static bool encode_automation(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkAutomation const *a = XTK_EL_DATA(el)->automation;
	if (!a) return true;
	for (size_t i = 0; i < sizeof(kAutoText) / sizeof(kAutoText [0]); i++) {
		char const *v = AT(char const *, a, kAutoText [i]);
		if (v && !SET(f_string(kAutoText [i].id, v))) return false;
	}
	for (size_t i = 0; i < sizeof(kAutoEnum) / sizeof(kAutoEnum [0]); i++) {
		uint32_t v = AT(uint32_t, a, kAutoEnum [i]);
		if (v && !SET(f_enum(kAutoEnum [i].id, v))) return false;
	}
	for (size_t i = 0; i < sizeof(kAutoFlag) / sizeof(kAutoFlag [0]); i++)
		if (AT(bool, a, kAutoFlag [i]) && !SET(f_bool(kAutoFlag [i].id, kAutoFlag [i].id != XTK_PROP_A11Y_DATA_VALID)))
			return false;
	for (size_t i = 0; i < sizeof(kAutoInt) / sizeof(kAutoInt [0]); i++) {
		int32_t v = AT(int32_t, a, kAutoInt [i]);
		if (v && !SET(f_i32(kAutoInt [i].id, v))) return false;
	}
	return true;
}

typedef struct MotionImplicitWire {
	uint32_t mask;
	float    opacity_dur;
	float    transform_dur;
	float    brush_dur;
} MotionImplicitWire;

typedef struct ConnectedCfgWire {
	uint32_t kind;
	uint32_t shadow;
	float    dip_x;
	float    dip_y;
	float    duration;
} ConnectedCfgWire;

static bool encode_style(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkStyle const *s = XTK_EL_DATA(el)->style;
	if (!s) return true;
	XtkField const fields [] = {
	  f_if((s->mask & XTK_STYLE_BACKGROUND) && s->background.rgba, f_color(XTK_PROP_STYLE_BG, s->background)),
	  f_if((s->mask & XTK_STYLE_BORDER_COLOR) && s->border_color.rgba, f_color(XTK_PROP_STYLE_BORDER, s->border_color)),
	  f_if(s->mask & XTK_STYLE_CORNER_RADIUS, f_f32(XTK_PROP_STYLE_RADIUS, s->corner_radius)),
	  f_if(s->mask & XTK_STYLE_BORDER_WIDTH, f_f32(XTK_PROP_STYLE_BORDER_W, s->border_width)),
	  f_if(s->mask & XTK_STYLE_OPACITY, f_f32(XTK_PROP_STYLE_OPACITY, s->opacity)),
	  f_if(s->mask & XTK_STYLE_TRANSLATE_X, f_f32(XTK_PROP_STYLE_TX, s->translate_x)),
	  f_if(s->mask & XTK_STYLE_TRANSLATE_Y, f_f32(XTK_PROP_STYLE_TY, s->translate_y)),
	  f_if(s->mask & XTK_STYLE_SCALE_X, f_f32(XTK_PROP_STYLE_SX, s->scale_x)),
	  f_if(s->mask & XTK_STYLE_SCALE_Y, f_f32(XTK_PROP_STYLE_SY, s->scale_y)),
	  f_if(s->mask & XTK_STYLE_ROTATION, f_f32(XTK_PROP_STYLE_ROTATION, s->rotation)),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_motion(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkMotion const *m = XTK_EL_DATA(el)->motion;
	if (!m) return true;
	MotionImplicitWire const wire = {
	  .mask          = m->implicit_mask,
	  .opacity_dur   = ( float ) m->opacity_duration,
	  .transform_dur = ( float ) m->transform_duration,
	  .brush_dur     = ( float ) m->brush_duration,
	};
	bool implicit
	  = m->implicit_mask || m->opacity_duration != 0.0 || m->transform_duration != 0.0 || m->brush_duration != 0.0;
	XtkField const fields [] = {
	  f_if(implicit, f_bytes(XTK_PROP_MOTION_IMPLICIT, &wire, sizeof(wire))),
	  f_if(m->enter_exit != 0, f_enum(XTK_PROP_MOTION_ENTER_EXIT, m->enter_exit)),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_connected(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkElState const       *data = XTK_EL_DATA(el);
	XtkConnectedDesc const *cfg  = data->connected_cfg;
	ConnectedCfgWire        wire = {0};
	if (cfg)
		wire = (ConnectedCfgWire) {
		  .kind     = ( uint32_t ) cfg->kind,
		  .shadow   = cfg->disable_shadow ? 0u : 1u,
		  .dip_x    = cfg->dip_x,
		  .dip_y    = cfg->dip_y,
		  .duration = ( float ) cfg->duration,
		};
	XtkField const fields [] = {
	  f_if(cfg, f_bytes(XTK_PROP_CONNECTED_CONFIG, &wire, sizeof(wire))),
	  f_if(data->connected_key, f_string(XTK_PROP_CONNECTED_KEY, data->connected_key)),
	  f_if(data->connected_coord, f_string(XTK_PROP_CONNECTED_COORD, data->connected_coord)),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_common(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkElState const *data      = XTK_EL_DATA(el);
	bool              def_stop  = xtk_catalog_tabstop(data->type);
	bool              stop      = data->tab_stop ? data->tab_stop > 0 : def_stop;
	XtkField const    fields [] = {
	  f_if(!isnan(data->width), f_f32(XTK_PROP_WIDTH, data->width)),
	  f_if(!isnan(data->height), f_f32(XTK_PROP_HEIGHT, data->height)),
	  f_if(data->grow != 0.0f, f_f32(XTK_PROP_GROW, data->grow)),
	  f_if(data->margin.left != 0.0f, f_f32(XTK_PROP_MARGIN_LEFT, data->margin.left)),
	  f_if(data->margin.top != 0.0f, f_f32(XTK_PROP_MARGIN_TOP, data->margin.top)),
	  f_if(data->margin.right != 0.0f, f_f32(XTK_PROP_MARGIN_RIGHT, data->margin.right)),
	  f_if(data->margin.bottom != 0.0f, f_f32(XTK_PROP_MARGIN_BOTTOM, data->margin.bottom)),
	  f_if(data->align_self != 0, f_enum(XTK_PROP_ALIGN_SELF, data->align_self)),
	  f_if(data->tooltip, f_string(XTK_PROP_TOOLTIP, data->tooltip)),
	  f_if(data->lang, f_string(XTK_PROP_LANG, data->lang)),
	  f_if(data->nav_slot, f_enum(XTK_PROP_NAV_SLOT, data->nav_slot)),
	  f_if(stop != def_stop, f_bool(XTK_PROP_TAB_STOP, stop)),
	  f_if(data->has_tab_index && data->tab_index != INT32_MAX, f_i32(XTK_PROP_TAB_INDEX, data->tab_index)),
	  f_if(data->tab_nav, f_enum(XTK_PROP_TAB_NAV, data->tab_nav)),
	};
	return EMIT_FIELDS(batch, target, fields)
	    && encode_automation(batch, target, el)
	    && encode_style(batch, target, el)
	    && encode_motion(batch, target, el)
	    && encode_connected(batch, target, el);
}

static bool encode_stack(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkCtrlType type = XTK_EL_DATA(el)->type;
	if (type != XTK_CTRL_CONTAINER && type != XTK_CTRL_CARD && type != XTK_CTRL_SCROLL) return true;
	XtkStackDesc const *stack     = XTK_EL_DETAIL(el, XtkStackDesc);
	XtkField const      fields [] = {
	  f_enum(XTK_PROP_ORIENTATION, XTK_EL_DATA(el)->stack_row ? XTK_STACK_ROW : XTK_STACK_COLUMN),
	  f_enum(XTK_PROP_ALIGN_ITEMS, stack->align ? stack->align : XENT_FLEX_ALIGN_START),
	  f_enum(XTK_PROP_JUSTIFY_CONTENT, stack->justify),
	  f_f32(XTK_PROP_GAP, stack->gap),
	  f_f32(XTK_PROP_PADDING_LEFT, stack->padding.left),
	  f_f32(XTK_PROP_PADDING_TOP, stack->padding.top),
	  f_f32(XTK_PROP_PADDING_RIGHT, stack->padding.right),
	  f_f32(XTK_PROP_PADDING_BOTTOM, stack->padding.bottom),
	  f_bool(XTK_PROP_FILL, stack->fill),
	  f_enum(XTK_PROP_WRAP, stack->wrap),
	  f_if(type != XTK_CTRL_SCROLL && stack->flow != 0, f_enum(XTK_PROP_FLOW_DIRECTION, stack->flow)),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_dragdrop(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkDragDropDetail const *detail = XTK_EL_DETAIL(el, XtkDragDropDetail);
	if (!detail) return true;
	XtkDragDropDesc const *dnd       = &detail->dnd;
	XtkField const         fields [] = {
	  f_if(dnd->drop != 0, f_enum(XTK_PROP_DROP_OPERATION, dnd->drop)),
	  f_if(dnd->drag_text, f_string(XTK_PROP_DRAG_TEXT, dnd->drag_text)),
	  f_if(dnd->drag_files, f_string(XTK_PROP_DRAG_FILES, dnd->drag_files)),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_input(XtkBatch *batch, XtkNodeRef target, XtkEl const *el, char const *content, bool disabled) {
	XtkField const fields [] = {
	  f_string(XTK_PROP_PLACEHOLDER, XTK_EL_DATA(el)->text),
	  f_string(XTK_PROP_TEXT, content),
	  f_bool(XTK_PROP_ENABLED, !disabled),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_password(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkTextBoxDesc const *d         = XTK_EL_DETAIL(el, XtkTextBoxDesc);
	XtkField const        fields [] = {
	  f_text(XTK_PROP_HEADER, d->header),
	  f_text(XTK_PROP_DESCRIPTION, d->description),
	  f_text(XTK_PROP_PASSWORD_CHAR, d->password_char),
	  f_if(d->max_length != 0, f_i32(XTK_PROP_MAX_LENGTH, d->max_length)),
	  f_if(d->reveal != 0, f_enum(XTK_PROP_REVEAL_MODE, d->reveal)),
	};
	return encode_input(batch, target, el, d->content, d->disabled) && EMIT_FIELDS(batch, target, fields);
}

static bool encode_textbox(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkTextBoxDesc const *d         = XTK_EL_DETAIL(el, XtkTextBoxDesc);
	XtkField const        fields [] = {
	  f_text(XTK_PROP_HEADER, d->header),
	  f_text(XTK_PROP_DESCRIPTION, d->description),
	  f_if(d->multiline, f_bool(XTK_PROP_MULTILINE, true)),
	  f_if(d->readonly, f_bool(XTK_PROP_READ_ONLY, true)),
	  f_if(d->wrap, f_bool(XTK_PROP_TEXT_WRAP, true)),
	  f_if(d->max_length != 0, f_i32(XTK_PROP_MAX_LENGTH, d->max_length)),
	  f_if(d->align != 0, f_enum(XTK_PROP_TEXT_ALIGN, d->align)),
	  f_if(d->casing != 0, f_enum(XTK_PROP_CHARACTER_CASING, d->casing)),
	  f_if(d->selection.tag != 0, f_i32(XTK_PROP_SELECTION_START, d->sel_start)),
	  f_if(d->selection.tag != 0, f_i32(XTK_PROP_SELECTION_LENGTH, d->sel_length)),
	};
	return encode_input(batch, target, el, d->content, d->disabled) && EMIT_FIELDS(batch, target, fields);
}

static bool encode_checkbox(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkToggleDesc const *d         = XTK_EL_DETAIL(el, XtkToggleDesc);
	XtkField const       fields [] = {
	  f_bool(XTK_PROP_CHECKED, d->checked),
	  f_if(d->three_state, f_bool(XTK_PROP_IS_THREE_STATE, true)),
	  f_if(d->indeterminate, f_bool(XTK_PROP_INDETERMINATE, true)),
	  f_click_mode(d->click_mode),
	  f_bool(XTK_PROP_ENABLED, !d->disabled),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_radio(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkToggleDesc const *d         = XTK_EL_DETAIL(el, XtkToggleDesc);
	XtkField const       fields [] = {
	  f_bool(XTK_PROP_CHECKED, d->checked),
	  f_click_mode(d->click_mode),
	  f_string(XTK_PROP_GROUP_NAME, d->group_name),
	  f_bool(XTK_PROP_ENABLED, !d->disabled),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_switch(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkToggleDesc const *d         = XTK_EL_DETAIL(el, XtkToggleDesc);
	XtkField const       fields [] = {
	  f_bool(XTK_PROP_CHECKED, d->checked),
	  f_click_mode(d->click_mode),
	  f_string(XTK_PROP_HEADER, d->header),
	  f_if(d->on_content, f_string(XTK_PROP_ON_CONTENT, d->on_content)),
	  f_if(d->off_content, f_string(XTK_PROP_OFF_CONTENT, d->off_content)),
	  f_bool(XTK_PROP_ENABLED, !d->disabled),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_button(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkButtonDesc const *d         = XTK_EL_DETAIL(el, XtkButtonDesc);
	bool                 repeat    = XTK_EL_DATA(el)->type == XTK_CTRL_REPEAT;
	int32_t              delay     = d->has_delay ? d->delay_ms : XTK_REPEAT_DELAY_DEFAULT;
	int32_t              interval  = d->interval_ms ? d->interval_ms : XTK_REPEAT_INTERVAL_DEFAULT;
	XtkField const       fields [] = {
	  f_icon(d->icon),
	  f_enum(XTK_PROP_BUTTON_STYLE, d->style),
	  f_click_mode(d->click_mode),
	  f_if(repeat && delay != XTK_REPEAT_DELAY_DEFAULT, f_i32(XTK_PROP_REPEAT_DELAY, delay)),
	  f_if(repeat && interval != XTK_REPEAT_INTERVAL_DEFAULT, f_i32(XTK_PROP_REPEAT_INTERVAL, interval)),
	  f_bool(XTK_PROP_ENABLED, !d->disabled),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_split_button(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkSplitDesc const *d         = XTK_EL_DETAIL(el, XtkSplitDesc);
	XtkField const      fields [] = {
	  f_if(XTK_EL_DATA(el)->type == XTK_CTRL_TOGGLESPLIT, f_bool(XTK_PROP_CHECKED, d->checked)),
	  f_icon(d->icon),
	  f_bool(XTK_PROP_ENABLED, !d->disabled),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_dropdown(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkDropdownDesc const *d         = XTK_EL_DETAIL(el, XtkDropdownDesc);
	XtkField const         fields [] = {
	  f_icon(d->icon),
	  f_enum(XTK_PROP_BUTTON_STYLE, d->style),
	  f_bool(XTK_PROP_ENABLED, !d->disabled),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_link(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkHyperlinkDesc const *d         = XTK_EL_DETAIL(el, XtkHyperlinkDesc);
	XtkField const          fields [] = {
	  f_string(XTK_PROP_URL, d->url),
	  f_click_mode(d->click_mode),
	  f_bool(XTK_PROP_ENABLED, !d->disabled),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_menu_item(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkMenuItemDetail const *d         = XTK_EL_DETAIL(el, XtkMenuItemDetail);
	XtkField const           fields [] = {
	  f_bool(XTK_PROP_ENABLED, !d->disabled),
	  f_if(d->kind != 0, f_enum(XTK_PROP_MENU_ITEM_KIND, d->kind)),
	  f_if(d->checked, f_bool(XTK_PROP_CHECKED, true)),
	  f_string(XTK_PROP_GROUP_NAME, d->group_name),
	  f_string(XTK_PROP_ACCELERATOR_TEXT, d->accel),
	  f_icon(d->icon),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_menufly(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkMenuFlyoutDesc const *d = XTK_EL_DETAIL(el, XtkMenuFlyoutDesc);
	if (!d) return true;
	XtkField const fields [] = {
	  f_if(d->has_open, f_bool(XTK_PROP_OPEN, d->open)),
	  f_if(d->has_placement, f_enum(XTK_PROP_PLACEMENT, d->placement)),
	  f_if(d->show_mode != 0, f_enum(XTK_PROP_SHOW_MODE, d->show_mode)),
	  f_if(d->overlay_mode != 0, f_enum(XTK_PROP_OVERLAY_MODE, d->overlay_mode)),
	  f_if(d->no_open_close_anim, f_bool(XTK_PROP_OPEN_CLOSE_ANIM, false)),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_tooltip(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkTooltipDesc const *d = XTK_EL_DETAIL(el, XtkTooltipDesc);
	if (!d) return true;
	XtkField const fields [] = {
	  f_if(d->disabled, f_bool(XTK_PROP_ENABLED, false)),
	  f_enum(XTK_PROP_PLACEMENT, d->placement),
	  f_if(d->offset_x != 0.0f, f_f32(XTK_PROP_OFFSET_X, d->offset_x)),
	  f_if(d->offset_y != 0.0f, f_f32(XTK_PROP_OFFSET_Y, d->offset_y)),
	  f_string(XTK_PROP_TARGET_ID, d->target_id),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_slider(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkSliderDesc const *d         = XTK_EL_DETAIL(el, XtkSliderDesc);
	XtkField const       fields [] = {
	  f_f32(XTK_PROP_MIN_F32, d->min),
	  f_f32(XTK_PROP_MAX_F32, d->max),
	  f_f32(XTK_PROP_STEP_F32, d->step),
	  f_f32(XTK_PROP_VALUE_F32, d->value),
	  f_f32(XTK_PROP_TICK_FREQUENCY, d->tick),
	  f_f32(XTK_PROP_SMALL_CHANGE, d->small_change),
	  f_f32(XTK_PROP_LARGE_CHANGE, d->large_change),
	  f_enum(XTK_PROP_TICK_PLACEMENT, d->tick_placement),
	  f_enum(XTK_PROP_SLIDER_SNAPS_TO, d->snap_to_ticks ? 1u : 0u),
	  f_bool(XTK_PROP_ENABLED, !d->disabled),
	  f_axis(d->vertical),
	  f_bool(XTK_PROP_IS_RANGE, d->range),
	  f_f32(XTK_PROP_RANGE_START, d->range_start),
	  f_f32(XTK_PROP_RANGE_END, d->range_end),
	  f_if(d->reversed, f_bool(XTK_PROP_DIRECTION_REVERSED, true)),
	  f_if(d->no_thumb_tooltip, f_bool(XTK_PROP_THUMB_TOOLTIP, false)),
	  f_if(d->vtip != 0, f_enum(XTK_PROP_VERTICAL_TIP_PLACEMENT, d->vtip)),
	  f_string(XTK_PROP_HEADER, d->header),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_scroll_bar(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkScrollBarDesc const *d         = XTK_EL_DETAIL(el, XtkScrollBarDesc);
	XtkField const          fields [] = {
	  f_f64(XTK_PROP_MIN_F64, d->min),
	  f_f64(XTK_PROP_MAX_F64, d->max),
	  f_f64(XTK_PROP_VALUE_F64, d->value),
	  f_f64(XTK_PROP_VIEWPORT_SIZE, d->viewport),
	  f_f32(XTK_PROP_SMALL_CHANGE, ( float ) d->small_change),
	  f_f32(XTK_PROP_LARGE_CHANGE, ( float ) d->large_change),
	  f_enum(XTK_PROP_ORIENTATION, d->horizontal),
	  f_bool(XTK_PROP_ENABLED, !d->disabled),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_colitem(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkColItemDesc const *d         = XTK_EL_DETAIL(el, XtkColItemDesc);
	XtkField const        fields [] = {
	  f_f32(XTK_PROP_WIDTH, d->width),
	  f_f32(XTK_PROP_MIN_WIDTH, d->min_width),
	  f_f32(XTK_PROP_MAX_WIDTH, d->max_width),
	  f_enum(XTK_PROP_TEXT_ALIGN, d->align),
	  f_enum(XTK_PROP_SORT_DIRECTION, d->sort),
	  f_bool(XTK_PROP_ENABLED, !d->unsortable),
	  f_bool(XTK_PROP_RESIZABLE, !d->fixed),
	  f_if(d->has_padding, f_f32(XTK_PROP_PADDING_LEFT, d->padding.left)),
	  f_if(d->has_padding, f_f32(XTK_PROP_PADDING_TOP, d->padding.top)),
	  f_if(d->has_padding, f_f32(XTK_PROP_PADDING_RIGHT, d->padding.right)),
	  f_if(d->has_padding, f_f32(XTK_PROP_PADDING_BOTTOM, d->padding.bottom)),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_commandbar(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkCommandBarDesc const *d         = XTK_EL_DETAIL(el, XtkCommandBarDesc);
	XtkField const           fields [] = {
	  f_bool(XTK_PROP_OPEN, d->open),
	  f_bool(XTK_PROP_IS_STICKY, d->sticky),
	  f_bool(XTK_PROP_DYNAMIC_OVERFLOW, d->dynamic),
	  f_bool(XTK_PROP_ENABLED, !d->disabled),
	  f_bool(XTK_PROP_FLAT, d->flat),
	  f_enum(XTK_PROP_CLOSED_DISPLAY_MODE, d->mode),
	  f_enum(XTK_PROP_DEFAULT_LABEL_POSITION, d->labels),
	  f_enum(XTK_PROP_OVERFLOW_BUTTON_VISIBILITY, d->more),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_appbar(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkAppBarDesc const *d         = XTK_EL_DETAIL(el, XtkAppBarDesc);
	XtkCtrlType          type      = XTK_EL_DATA(el)->type;
	bool                 button    = type == XTK_CTRL_APPBARBUTTON || type == XTK_CTRL_APPBARTOGGLE;
	bool                 padding   = type == XTK_CTRL_APPBARELEMENT && d->has_padding;
	uint32_t             label     = d->label_collapsed ? XTK_ELEMENT_LABEL_COLLAPSED : XTK_ELEMENT_LABEL_DEFAULT;
	XtkField const       fields [] = {
	  f_if(button, f_string(XTK_PROP_ICON, d->icon)),
	  f_if(button, f_string(XTK_PROP_ACCELERATOR_TEXT, d->accel)),
	  f_bool(XTK_PROP_SECONDARY, d->secondary),
	  f_i32(XTK_PROP_DYNAMIC_OVERFLOW_ORDER, d->order),
	  f_if(type != XTK_CTRL_APPBARSEP, f_bool(XTK_PROP_ENABLED, !d->disabled)),
	  f_if(button, f_enum(XTK_PROP_LABEL_POSITION, label)),
	  f_if(type == XTK_CTRL_APPBARTOGGLE, f_bool(XTK_PROP_CHECKED, d->checked)),
	  f_if(button && d->click_mode != XTK_CLICK_RELEASE, f_enum(XTK_PROP_CLICK_MODE, d->click_mode)),
	  f_if(padding, f_f32(XTK_PROP_PADDING_LEFT, d->padding.left)),
	  f_if(padding, f_f32(XTK_PROP_PADDING_TOP, d->padding.top)),
	  f_if(padding, f_f32(XTK_PROP_PADDING_RIGHT, d->padding.right)),
	  f_if(padding, f_f32(XTK_PROP_PADDING_BOTTOM, d->padding.bottom)),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_progress(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkProgressDesc const *d         = XTK_EL_DETAIL(el, XtkProgressDesc);
	bool                   bar       = XTK_EL_DATA(el)->type == XTK_CTRL_PROGRESS;
	XtkField const         fields [] = {
	  f_f32(XTK_PROP_MIN_F32, d->min),
	  f_f32(XTK_PROP_MAX_F32, d->max),
	  f_f32(XTK_PROP_VALUE_F32, d->value),
	  f_bool(XTK_PROP_INDETERMINATE, d->indeterminate),
	  f_if(bar && d->padding.left != 0.0f, f_f32(XTK_PROP_PADDING_LEFT, d->padding.left)),
	  f_if(bar && d->padding.top != 0.0f, f_f32(XTK_PROP_PADDING_TOP, d->padding.top)),
	  f_if(bar && d->padding.right != 0.0f, f_f32(XTK_PROP_PADDING_RIGHT, d->padding.right)),
	  f_if(bar && d->padding.bottom != 0.0f, f_f32(XTK_PROP_PADDING_BOTTOM, d->padding.bottom)),
	  f_if(bar && d->border_width != 0.0f, f_f32(XTK_PROP_PROGRESS_BORDER_WIDTH, d->border_width)),
	  f_if(bar, f_enum(XTK_PROP_PROGRESS_STATE, d->state)),
	  f_if(!bar, f_bool(XTK_PROP_PROGRESS_ACTIVE, !d->inactive)),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_number(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkNumberDesc const *d         = XTK_EL_DETAIL(el, XtkNumberDesc);
	XtkField const       fields [] = {
	  f_f64(XTK_PROP_MIN_F64, d->min),
	  f_f64(XTK_PROP_MAX_F64, d->max),
	  f_f64(XTK_PROP_STEP_F64, d->step),
	  f_f64(XTK_PROP_VALUE_F64, d->value),
	  f_bool(XTK_PROP_ENABLED, !d->disabled),
	  f_enum(XTK_PROP_SPIN_PLACEMENT, d->spin),
	  f_f64(XTK_PROP_LARGE_STEP_F64, d->large_step),
	  f_enum(XTK_PROP_VALIDATION_MODE, d->validation),
	  f_bool(XTK_PROP_WRAP_ENABLED, d->wrap),
	  f_bool(XTK_PROP_ACCEPTS_EXPRESSION, d->expression),
	  f_enum(XTK_PROP_TEXT_ALIGN, d->align),
	  f_text(XTK_PROP_HEADER, d->header),
	  f_text(XTK_PROP_DESCRIPTION, d->description),
	  f_text(XTK_PROP_PLACEHOLDER, d->placeholder),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_image(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkImageDesc const *d         = XTK_EL_DETAIL(el, XtkImageDesc);
	XtkField const      fields [] = {
	  f_resource(XTK_PROP_IMAGE_SOURCE, d->source),
	  f_enum(XTK_PROP_IMAGE_STRETCH, d->stretch),
	  f_if(d->nine.left != 0.0f, f_f32(XTK_PROP_NINE_GRID_LEFT, d->nine.left)),
	  f_if(d->nine.top != 0.0f, f_f32(XTK_PROP_NINE_GRID_TOP, d->nine.top)),
	  f_if(d->nine.right != 0.0f, f_f32(XTK_PROP_NINE_GRID_RIGHT, d->nine.right)),
	  f_if(d->nine.bottom != 0.0f, f_f32(XTK_PROP_NINE_GRID_BOTTOM, d->nine.bottom)),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_badge(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkBadgeDesc const *d         = XTK_EL_DETAIL(el, XtkBadgeDesc);
	XtkField const      fields [] = {
	  f_enum(XTK_PROP_BADGE_MODE, d->mode),
	  f_i32(XTK_PROP_BADGE_VALUE, d->value),
	  f_string(XTK_PROP_ICON, d->icon),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_text(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkTextDesc const *d         = XTK_EL_DETAIL(el, XtkTextDesc);
	XtkField const     fields [] = {
	  f_text(XTK_PROP_FONT_FAMILY, d->font_family),
	  f_if(d->size != 0.0f, f_f32(XTK_PROP_FONT_SIZE, d->size > 0.0f ? d->size : 0.0f)),
	  f_if(d->weight != 0, f_enum(XTK_PROP_FONT_WEIGHT, d->weight)),
	  f_if(d->font_style != 0, f_enum(XTK_PROP_FONT_STYLE, d->font_style)),
	  f_if(d->decorations != 0, f_i32(XTK_PROP_TEXT_DECORATIONS, d->decorations)),
	  f_enum(XTK_PROP_TEXT_ALIGN, d->align),
	  f_color(XTK_PROP_FOREGROUND, d->color),
	  f_if(d->max_lines != 0, f_i32(XTK_PROP_MAX_LINES, ( int32_t ) d->max_lines)),
	  f_if(d->trim != 0, f_enum(XTK_PROP_TEXT_TRIM, d->trim)),
	  f_if(d->nowrap, f_bool(XTK_PROP_TEXT_WRAP, false)),
	  f_if(d->selectable, f_bool(XTK_PROP_SELECTABLE, true)),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_list_item(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	return SET(f_bool(XTK_PROP_SELECTED, XTK_EL_DETAIL(el, XtkListItemDesc)->selected));
}

static bool encode_scroll(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkScrollDesc const *d         = &XTK_EL_DETAIL(el, XtkScrollDetail)->scroll;
	XtkField const       fields [] = {
	  f_if(d->hbar != 0, f_enum(XTK_PROP_H_SCROLLBAR_VIS, d->hbar)),
	  f_if(d->vbar != 0, f_enum(XTK_PROP_V_SCROLLBAR_VIS, d->vbar)),
	  f_if(d->hmode != 0, f_enum(XTK_PROP_H_SCROLL_MODE, d->hmode)),
	  f_if(d->vmode != 0, f_enum(XTK_PROP_V_SCROLL_MODE, d->vmode)),
	  f_if(d->hanchor != 0.0f, f_f32(XTK_PROP_H_ANCHOR_RATIO, d->hanchor)),
	  f_if(d->vanchor != 0.0f, f_f32(XTK_PROP_V_ANCHOR_RATIO, d->vanchor)),
	  f_if(d->scroll.tag != 0, f_f32(XTK_PROP_SCROLL_X, d->x)),
	  f_if(d->scroll.tag != 0, f_f32(XTK_PROP_SCROLL_Y, d->y)),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_colheader(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkScrollDesc const *d = XTK_EL_DETAIL(el, XtkScrollDesc);
	return !d || EMIT_FIELDS(batch, target, (XtkField const []) {f_offset(XTK_PROP_SCROLL_X, d->x, d->scroll)});
}

static bool encode_list_host(XtkBatch *batch, XtkNodeRef target, XtkEl const *el, bool skip_model) {
	XtkListDesc const *d         = XTK_EL_DETAIL(el, XtkListDesc);
	XtkCtrlType        type      = XTK_EL_DATA(el)->type;
	bool               view      = type == XTK_CTRL_ITEMSVIEW;
	bool               groups    = !skip_model && d->ngroup > 0 && (type == XTK_CTRL_LIST || type == XTK_CTRL_GRIDVIEW);
	bool               names     = !skip_model && d->nname > 0 && !view && type != XTK_CTRL_REPEATER;
	XtkField const     layout [] = {
	  f_i32(XTK_PROP_ITEM_COUNT, d->nitem),
	  f_f32(XTK_PROP_ITEM_HEIGHT, d->itemh),
	  f_f32(XTK_PROP_ITEM_WIDTH, d->itemw),
	  f_i32(XTK_PROP_COLUMN_COUNT, d->ncol),
	  f_if(view && d->gap != 0.0f, f_f32(XTK_PROP_GAP, d->gap)),
	  f_if(d->rect_select, f_bool(XTK_PROP_RECTANGLE_SELECTION, true)),
	  f_if(!d->no_multi_checkbox, f_bool(XTK_PROP_MULTI_CHECKBOX, true)),
	  f_if(!d->no_follow_focus, f_bool(XTK_PROP_SELECTION_FOLLOWS_FOCUS, true)),
	  f_if(d->has_cache_length, f_f32(XTK_PROP_CACHE_LENGTH, d->cache_length)),
	  f_if(d->contentw > 0.0f, f_f32(XTK_PROP_CONTENT_WIDTH, d->contentw)),
	  f_if(groups, f_bytes(XTK_PROP_GROUPS, d->groups, sizeof(*d->groups) * ( size_t ) d->ngroup)),
	};
	XtkField const state [] = {
	  f_offset(XTK_PROP_SCROLL_X, d->scroll_x, d->scroll),
	  f_offset(XTK_PROP_SCROLL_Y, d->scroll_y, d->scroll),
	  f_enum(XTK_PROP_SELECTION_MODE, d->sel_mode),
	  f_i32(XTK_PROP_SELECTED_INDEX, d->sel),
	  f_i32(XTK_PROP_REALIZED_FIRST, XTK_EL_DATA(el)->virtual_first),
	  f_ranges(d->sel_ranges, d->nsel_range),
	  f_if(view, f_bool(XTK_PROP_ITEM_INVOKED_ENABLED, d->item_invoked_enabled)),
	};
	return EMIT_FIELDS(batch, target, layout)
	    && (!names || xtk_items_strings(batch, target, d->names, d->nname))
	    && EMIT_FIELDS(batch, target, state);
}

static bool encode_expander(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkExpanderDesc const *d         = XTK_EL_DETAIL(el, XtkExpanderDesc);
	XtkField const         fields [] = {
	  f_f32(XTK_PROP_WIDTH, d->w),
	  f_f32(XTK_PROP_CONTENT_HEIGHT, d->contenth),
	  f_if(d->direction != 0, f_enum(XTK_PROP_EXPAND_DIRECTION, d->direction)),
	  f_bool(XTK_PROP_EXPANDED, d->expanded),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_settings_card(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkSettingsCardDesc const *d         = XTK_EL_DETAIL(el, XtkSettingsCardDesc);
	XtkField const             fields [] = {
	  f_string(XTK_PROP_ICON, d->icon),
	  f_string(XTK_PROP_DESCRIPTION, d->description),
	  f_string(XTK_PROP_ACTION_ICON, d->action_icon),
	  f_string(XTK_PROP_ACTION_TOOLTIP, d->action_tip),
	  f_if(d->clickable, f_bool(XTK_PROP_CLICK_ENABLED, true)),
	  f_if(d->hide_action_icon, f_bool(XTK_PROP_ACTION_VISIBLE, false)),
	  f_if(d->align != 0, f_enum(XTK_PROP_CONTENT_ALIGN, d->align)),
	  f_if(d->wrap_width != 0.0f, f_f32(XTK_PROP_WRAP_THRESHOLD, d->wrap_width)),
	  f_if(d->no_icon_width != 0.0f, f_f32(XTK_PROP_WRAP_NO_ICON_THRESHOLD, d->no_icon_width)),
	  f_if(d->disabled, f_bool(XTK_PROP_ENABLED, false)),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_settings_expander(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkSettingsExpanderDesc const *d         = XTK_EL_DETAIL(el, XtkSettingsExpanderDesc);
	XtkField const                 fields [] = {
	  f_string(XTK_PROP_ICON, d->icon),
	  f_string(XTK_PROP_DESCRIPTION, d->description),
	  f_if(d->wrap_width != 0.0f, f_f32(XTK_PROP_WRAP_THRESHOLD, d->wrap_width)),
	  f_if(d->no_icon_width != 0.0f, f_f32(XTK_PROP_WRAP_NO_ICON_THRESHOLD, d->no_icon_width)),
	  f_if(d->disabled, f_bool(XTK_PROP_ENABLED, false)),
	  f_bool(XTK_PROP_EXPANDED, d->expanded),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_info_bar(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkInfoBarDesc const *d         = XTK_EL_DETAIL(el, XtkInfoBarDesc);
	XtkField const        fields [] = {
	  f_string(XTK_PROP_MESSAGE, d->message),
	  f_string(XTK_PROP_ICON, d->icon),
	  f_string(XTK_PROP_ACTION_TEXT, d->action_text),
	  f_enum(XTK_PROP_SEVERITY, d->severity),
	  f_bool(XTK_PROP_CLOSABLE, d->closable),
	  f_if(d->hide_icon, f_bool(XTK_PROP_ICON_VISIBLE, false)),
	  f_bool(XTK_PROP_OPEN, !d->closed),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_dialog(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkDialogDesc const *d         = XTK_EL_DETAIL(el, XtkDialogDesc);
	XtkField const       fields [] = {
	  f_string(XTK_PROP_PRIMARY_TEXT, d->primary),
	  f_string(XTK_PROP_SECONDARY_TEXT, d->secondary),
	  f_string(XTK_PROP_CLOSE_TEXT, d->close),
	  f_f32(XTK_PROP_WIDTH, d->w),
	  f_f32(XTK_PROP_CONTENT_HEIGHT, d->contenth),
	  f_enum(XTK_PROP_DIALOG_DEFAULT_BUTTON, d->default_button),
	  f_if(d->no_primary, f_bool(XTK_PROP_PRIMARY_ENABLED, false)),
	  f_if(d->no_secondary, f_bool(XTK_PROP_SECONDARY_ENABLED, false)),
	  f_if(d->full_size, f_bool(XTK_PROP_FULL_SIZE, true)),
	  f_if(d->cancel_close, f_bool(XTK_PROP_CLOSABLE, false)),
	  f_if(d->defer_close, f_bool(XTK_PROP_DEFER_CLOSE, true)),
	  f_bool(XTK_PROP_OPEN, d->open),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_teaching_tip(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkTeachingTipDesc const *d         = XTK_EL_DETAIL(el, XtkTeachingTipDesc);
	XtkField const            fields [] = {
	  f_string(XTK_PROP_SUBTITLE, d->subtitle),
	  f_string(XTK_PROP_ICON, d->icon),
	  f_string(XTK_PROP_ACTION_TEXT, d->action_text),
	  f_string(XTK_PROP_CLOSE_TEXT, d->close_text),
	  f_enum(XTK_PROP_PLACEMENT, d->placement),
	  f_enum(XTK_PROP_TAIL_VISIBILITY, d->tail),
	  f_bool(XTK_PROP_ACTION_ACCENT, d->action_accent),
	  f_bool(XTK_PROP_UNTARGETED, d->untargeted),
	  f_bool(XTK_PROP_LIGHT_DISMISS, d->light_dismiss),
	  f_f32(XTK_PROP_PLACEMENT_MARGIN, d->placement_margin),
	  f_if(d->unconstrained, f_bool(XTK_PROP_CONSTRAIN_TO_ROOT, false)),
	  f_if(d->hero_placement != 0, f_enum(XTK_PROP_HERO_PLACEMENT, d->hero_placement)),
	  f_bool(XTK_PROP_OPEN, d->open),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_refresh(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkRefreshDesc const *d         = XTK_EL_DETAIL(el, XtkRefreshDesc);
	XtkField const        fields [] = {
	  f_enum(XTK_PROP_PULL_DIRECTION, d->direction),
	  f_f32(XTK_PROP_VISUALIZER_SIZE, d->visualizer_size > 0.0f ? d->visualizer_size : 100.0f),
	  f_f32(XTK_PROP_THRESHOLD_RATIO, d->threshold_ratio > 0.0f ? d->threshold_ratio : 0.8f),
	  f_bool(XTK_PROP_REFRESHING, d->is_refreshing),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_radio_buttons(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkRadioButtonsDesc const *d         = XTK_EL_DETAIL(el, XtkRadioButtonsDesc);
	XtkField const             fields [] = {
	  f_i32(XTK_PROP_SELECTED_INDEX, d->sel),
	  f_i32(XTK_PROP_COLUMN_COUNT, d->max_columns > 0 ? d->max_columns : 1),
	  f_bool(XTK_PROP_ENABLED, !d->disabled),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_selector_bar(XtkBatch *batch, XtkNodeRef target, XtkEl const *el, bool skip_model) {
	XtkSelectorBarDesc const *d         = XTK_EL_DETAIL(el, XtkSelectorBarDesc);
	XtkField const            fields [] = {
	  f_i32(XTK_PROP_ITEM_COUNT, d->nitem),
	  f_i32(XTK_PROP_SELECTED_INDEX, d->sel),
	};
	return (skip_model || xtk_items_selector(batch, target, d->items, d->nitem)) && EMIT_FIELDS(batch, target, fields);
}

static bool encode_segmented(XtkBatch *batch, XtkNodeRef target, XtkEl const *el, bool skip_model) {
	XtkSegmentedDesc const *d       = XTK_EL_DETAIL(el, XtkSegmentedDesc);
	XtkField const          look [] = {
	  f_if(d->style != 0, f_enum(XTK_PROP_SEGMENTED_STYLE, d->style)),
	  f_if(d->vertical, f_axis(true)),
	  f_if(d->sel_mode != 0, f_enum(XTK_PROP_SELECTION_MODE, d->sel_mode)),
	  f_if(d->disabled, f_bool(XTK_PROP_ENABLED, false)),
	};
	XtkField const selection [] = {
	  f_i32(XTK_PROP_ITEM_COUNT, d->nitem),
	  f_i32(XTK_PROP_SELECTED_INDEX, d->sel),
	  f_ranges(d->sel_ranges, d->nsel_range),
	};
	return EMIT_FIELDS(batch, target, look)
	    && (skip_model || xtk_items_segmented(batch, target, d->items, d->nitem))
	    && EMIT_FIELDS(batch, target, selection);
}

static bool encode_breadcrumb(XtkBatch *batch, XtkNodeRef target, XtkEl const *el, bool skip_model) {
	XtkBreadcrumbDesc const *d         = XTK_EL_DETAIL(el, XtkBreadcrumbDesc);
	XtkField const           fields [] = {
	  f_i32(XTK_PROP_ITEM_COUNT, d->nitem),
	  f_bool(XTK_PROP_ENABLED, !d->disabled),
	};
	return (skip_model || xtk_items_strings(batch, target, d->items, d->nitem)) && EMIT_FIELDS(batch, target, fields);
}

static bool encode_combo(XtkBatch *batch, XtkNodeRef target, XtkEl const *el, bool skip_model) {
	XtkComboDesc const *d         = XTK_EL_DETAIL(el, XtkComboDesc);
	XtkField const      fields [] = {
	  f_i32(XTK_PROP_SELECTED_INDEX, d->sel),
	  f_if(d->editable, f_bool(XTK_PROP_IS_EDITABLE, true)),
	  f_if(d->content, f_string(XTK_PROP_TEXT, d->content)),
	  f_f32(XTK_PROP_MAX_DROPDOWN_HEIGHT, d->max_dropdown_h),
	  f_bool(XTK_PROP_TEXT_SEARCH, !d->no_text_search),
	  f_if(d->on_open.tag != 0, f_bool(XTK_PROP_OPEN, d->open)),
	  f_text(XTK_PROP_HEADER, d->header),
	  f_text(XTK_PROP_DESCRIPTION, d->description),
	  f_string(XTK_PROP_PLACEHOLDER, XTK_EL_DATA(el)->text),
	};
	return (skip_model || xtk_items_strings(batch, target, d->items, d->nitem)) && EMIT_FIELDS(batch, target, fields);
}

static bool encode_looping(XtkBatch *batch, XtkNodeRef target, XtkEl const *el, bool skip_model) {
	XtkLoopingDesc const *d         = XTK_EL_DETAIL(el, XtkLoopingDesc);
	XtkField const        fields [] = {
	  f_f32(XTK_PROP_ITEM_HEIGHT, d->itemh),
	  f_f32(XTK_PROP_ITEM_WIDTH, d->itemw),
	  f_bool(XTK_PROP_SHOULD_LOOP, d->loop),
	  f_i32(XTK_PROP_SELECTED_INDEX, d->sel),
	  f_bool(XTK_PROP_ENABLED, !d->disabled),
	};
	return (skip_model || xtk_items_strings(batch, target, d->items, d->nitem)) && EMIT_FIELDS(batch, target, fields);
}

static bool encode_suggest(XtkBatch *batch, XtkNodeRef target, XtkEl const *el, bool skip_model) {
	XtkAutoSuggestDesc const *d         = XTK_EL_DETAIL(el, XtkAutoSuggestDesc);
	XtkField const            fields [] = {
	  f_string(XTK_PROP_ICON, d->query_icon),
	  f_text(XTK_PROP_HEADER, d->header),
	  f_text(XTK_PROP_DESCRIPTION, d->description),
	  f_f32(XTK_PROP_MAX_SUGGESTION_HEIGHT, d->max_list_h),
	  f_bool(XTK_PROP_UPDATE_TEXT_ON_SELECT, !d->keep_text_on_select),
	  f_if(d->on_open.tag != 0, f_bool(XTK_PROP_OPEN, d->open)),
	};
	return encode_input(batch, target, el, d->content, d->disabled)
	    && (skip_model || xtk_items_strings(batch, target, d->suggestions, d->nitem))
	    && EMIT_FIELDS(batch, target, fields);
}

static bool encode_flip(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkFlipDesc const *d         = XTK_EL_DETAIL(el, XtkFlipDesc);
	XtkField const     fields [] = {f_i32(XTK_PROP_SELECTED_INDEX, d->sel), f_axis(d->vertical)};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_tabs(XtkBatch *batch, XtkNodeRef target, XtkEl const *el, bool skip_model) {
	XtkTabViewDesc const *d = XTK_EL_DETAIL(el, XtkTabViewDesc);
	if (!skip_model && !xtk_items_tabs(batch, target, d->tabs, d->ntab)) return false;
	bool pinned = false;
	for (int i = 0; i < d->ntab && !pinned; i++) pinned = d->tabs [i].not_closable;
	if (pinned && !xtk_items_tabclosable(batch, target, d->tabs, d->ntab)) return false;
	XtkField const fields [] = {
	  f_enum(XTK_PROP_TAB_WIDTH_MODE, d->width_mode),
	  f_enum(XTK_PROP_CLOSE_OVERLAY_MODE, d->close_overlay),
	  f_if(d->no_reorder, f_bool(XTK_PROP_CAN_REORDER, false)),
	  f_i32(XTK_PROP_ITEM_COUNT, d->ntab),
	  f_bool(XTK_PROP_ADD_VISIBLE, d->add.tag != 0),
	  f_i32(XTK_PROP_SELECTED_INDEX, d->sel),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_pips(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkPipsDesc const *d         = XTK_EL_DETAIL(el, XtkPipsDesc);
	XtkField const     fields [] = {
	  f_i32(XTK_PROP_ITEM_COUNT, d->nitem),
	  f_i32(XTK_PROP_SELECTED_INDEX, d->sel),
	  f_i32(XTK_PROP_MAX_VISIBLE, d->max_visible),
	  f_axis(d->vertical),
	  f_enum(XTK_PROP_NAV_VISIBILITY, d->nav),
	  f_if(d->prev != 0, f_enum(XTK_PROP_PREV_VISIBILITY, d->prev)),
	  f_if(d->next != 0, f_enum(XTK_PROP_NEXT_VISIBILITY, d->next)),
	  f_enum(XTK_PROP_WRAP_MODE, d->wrap),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_rating(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	static FieldAt const texts [] = {
	  {XTK_PROP_TEXT,                           offsetof(XtkRatingDesc, caption)                },
	  {XTK_PROP_RATING_GLYPH,                   offsetof(XtkRatingDesc, glyph)                  },
	  {XTK_PROP_RATING_UNSET_GLYPH,             offsetof(XtkRatingDesc, unset_glyph)            },
	  {XTK_PROP_RATING_PLACEHOLDER_GLYPH,       offsetof(XtkRatingDesc, placeholder_glyph)      },
	  {XTK_PROP_RATING_HOVER_GLYPH,             offsetof(XtkRatingDesc, hover_glyph)            },
	  {XTK_PROP_RATING_HOVER_PLACEHOLDER_GLYPH, offsetof(XtkRatingDesc, hover_placeholder_glyph)},
	  {XTK_PROP_RATING_DISABLED_GLYPH,          offsetof(XtkRatingDesc, disabled_glyph)         },
	};
	static FieldAt const images [] = {
	  {XTK_PROP_RATING_IMAGE,                   offsetof(XtkRatingDesc, image)                  },
	  {XTK_PROP_RATING_UNSET_IMAGE,             offsetof(XtkRatingDesc, unset_image)            },
	  {XTK_PROP_RATING_PLACEHOLDER_IMAGE,       offsetof(XtkRatingDesc, placeholder_image)      },
	  {XTK_PROP_RATING_HOVER_IMAGE,             offsetof(XtkRatingDesc, hover_image)            },
	  {XTK_PROP_RATING_HOVER_PLACEHOLDER_IMAGE, offsetof(XtkRatingDesc, hover_placeholder_image)},
	  {XTK_PROP_RATING_DISABLED_IMAGE,          offsetof(XtkRatingDesc, disabled_image)         },
	};
	XtkRatingDesc const *d         = XTK_EL_DETAIL(el, XtkRatingDesc);
	XtkField const       fields [] = {
	  f_f64(XTK_PROP_VALUE_F64, d->value),
	  f_f64(XTK_PROP_MAX_F64, d->max_rating > 0 ? d->max_rating : 5),
	  f_f64(XTK_PROP_PLACEHOLDER_F64, d->placeholder_value),
	  f_i32(XTK_PROP_INITIAL_VALUE, d->initial_set_value),
	  f_bool(XTK_PROP_CLEAR_ENABLED, d->is_clear_enabled),
	  f_bool(XTK_PROP_READ_ONLY, d->is_read_only),
	};
	if (!EMIT_FIELDS(batch, target, fields)) return false;
	for (size_t i = 0; i < sizeof(texts) / sizeof(texts [0]); i++)
		if (!SET(f_string(texts [i].id, AT(char const *, d, texts [i])))) return false;
	for (size_t i = 0; i < sizeof(images) / sizeof(images [0]); i++) {
		XtkResource image = AT(XtkResource, d, images [i]);
		if (image != XTK_RESOURCE_INVALID && !SET(f_resource(images [i].id, image))) return false;
	}
	return true;
}

static bool encode_tree_item(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkListItemDesc const *d = XTK_EL_DETAIL(el, XtkListItemDesc);
	if (!d) return true;
	XtkField const fields [] = {f_bool(XTK_PROP_EXPANDED, d->expanded), f_icon(d->icon)};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_tree(XtkBatch *batch, XtkNodeRef target, XtkEl const *el, bool skip_model) {
	XtkTreeDesc const *d       = XTK_EL_DETAIL(el, XtkTreeDesc);
	bool               single  = d->sel_mode == XTK_TREE_SELECT_SINGLE;
	XtkField const     look [] = {
	  f_f32(XTK_PROP_ITEM_HEIGHT, d->rowh > 0.0f ? d->rowh : 32.0f),
	  f_enum(XTK_PROP_SELECTION_MODE, d->sel_mode),
	  f_if(d->cells > 0, f_i32(XTK_PROP_COLUMN_COUNT, d->cells)),
	  f_if(XTK_EL_DATA(el)->virtualized, f_i32(XTK_PROP_REALIZED_FIRST, XTK_EL_DATA(el)->virtual_first)),
	  f_if(d->contentw > 0.0f, f_f32(XTK_PROP_CONTENT_WIDTH, d->contentw)),
	  f_string(XTK_PROP_EXPANDED_GLYPH, d->expanded_glyph),
	  f_string(XTK_PROP_COLLAPSED_GLYPH, d->collapsed_glyph),
	};
	XtkField const state [] = {
	  f_offset(XTK_PROP_SCROLL_X, d->scroll_x, d->scroll),
	  f_offset(XTK_PROP_SCROLL_Y, d->scroll_y, d->scroll),
	  f_if(single && d->sel != 0, f_i32(XTK_PROP_SELECTED_INDEX, d->sel > 0 ? d->sel - 1 : -1)),
	};
	return EMIT_FIELDS(batch, target, look)
	    && (skip_model || xtk_items_tree(batch, target, d))
	    && EMIT_FIELDS(batch, target, state);
}

static bool encode_person_picture(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkPersonPictureDesc const *d         = XTK_EL_DETAIL(el, XtkPersonPictureDesc);
	float                       size      = d->size > 0.0f ? d->size : 96.0f;
	XtkField const              fields [] = {
	  f_string(XTK_PROP_TEXT, d->display_name),
	  f_string(XTK_PROP_INITIALS, d->initials),
	  f_string(XTK_PROP_BADGE_GLYPH, d->badge_glyph),
	  f_string(XTK_PROP_BADGE_TEXT, d->badge_text),
	  f_resource(XTK_PROP_IMAGE_SOURCE, d->image),
	  f_resource(XTK_PROP_BADGE_IMAGE_SOURCE, d->badge_image),
	  f_f32(XTK_PROP_WIDTH, size),
	  f_f32(XTK_PROP_HEIGHT, size),
	  f_i32(XTK_PROP_BADGE_VALUE, d->badge_number),
	  f_bool(XTK_PROP_IS_GROUP, d->is_group),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_pager(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkPagerDesc const *d         = XTK_EL_DETAIL(el, XtkPagerDesc);
	XtkField const      fields [] = {
	  f_i32(XTK_PROP_ITEM_COUNT, d->nitem),
	  f_i32(XTK_PROP_SELECTED_INDEX, d->sel),
	  f_enum(XTK_PROP_DISPLAY_MODE, d->display_mode),
	  f_enum(XTK_PROP_FIRST_BUTTON, d->first_button),
	  f_enum(XTK_PROP_PREVIOUS_BUTTON, d->prev_button),
	  f_enum(XTK_PROP_NEXT_BUTTON, d->next_button),
	  f_enum(XTK_PROP_LAST_BUTTON, d->last_button),
	  f_bool(XTK_PROP_HIDE_ENDS, d->hide_ends),
	  f_string(XTK_PROP_PREFIX, d->prefix),
	  f_string(XTK_PROP_SUFFIX, d->suffix),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_split_view(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkSplitViewDesc const *d         = XTK_EL_DETAIL(el, XtkSplitViewDesc);
	XtkField const          fields [] = {
	  f_enum(XTK_PROP_DISPLAY_MODE, d->display_mode),
	  f_enum(XTK_PROP_PANE_PLACEMENT, d->pane_placement),
	  f_enum(XTK_PROP_OVERLAY_MODE, d->overlay_mode),
	  f_f32(XTK_PROP_OPEN_PANE_LENGTH, d->open_pane_length),
	  f_f32(XTK_PROP_COMPACT_PANE_LENGTH, d->compact_pane_length),
	  f_bool(XTK_PROP_OPEN, d->pane_open),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_title_bar(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkTitleBarDesc const *d         = XTK_EL_DETAIL(el, XtkTitleBarDesc);
	XtkField const         fields [] = {
	  f_if(d->icon_image != 0, f_resource(XTK_PROP_IMAGE_SOURCE, d->icon_image)),
	  f_string(XTK_PROP_ICON, d->icon),
	  f_string(XTK_PROP_SUBTITLE, d->subtitle),
	  f_bool(XTK_PROP_SHOW_BACK, d->show_back),
	  f_bool(XTK_PROP_BACK_DISABLED, d->back_disabled),
	  f_bool(XTK_PROP_SHOW_PANE_TOGGLE, d->show_pane_toggle),
	  f_bool(XTK_PROP_INTEGRATE_WINDOW, d->integrate_window),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_nav(XtkBatch *batch, XtkNodeRef target, XtkEl const *el, bool skip_model) {
	XtkNavDesc const *d         = XTK_EL_DETAIL(el, XtkNavDesc);
	XtkField const    fields [] = {
	  f_if(d->pane_mode != 0, f_enum(XTK_PROP_DISPLAY_MODE, d->pane_mode)),
	  f_i32(XTK_PROP_SELECTED_INDEX, d->sel),
	  f_if(d->hide_settings, f_bool(XTK_PROP_SETTINGS_VISIBLE, false)),
	  f_if(d->hide_header, f_bool(XTK_PROP_ALWAYS_SHOW_HEADER, false)),
	  f_if(d->back_button != 0, f_enum(XTK_PROP_NAV_BACK_BUTTON, d->back_button)),
	  f_if(d->back_enabled, f_bool(XTK_PROP_NAV_BACK_ENABLED, true)),
	  f_if(d->hide_pane_toggle, f_bool(XTK_PROP_SHOW_PANE_TOGGLE, false)),
	  f_if(d->selection_follows_focus, f_bool(XTK_PROP_SELECTION_FOLLOWS_FOCUS, true)),
	  f_f32(XTK_PROP_OPEN_PANE_LENGTH, d->open_pane_length),
	  f_f32(XTK_PROP_COMPACT_PANE_LENGTH, d->compact_pane_length),
	  f_f32(XTK_PROP_COMPACT_THRESHOLD, d->compact_threshold),
	  f_f32(XTK_PROP_EXPANDED_THRESHOLD, d->expanded_threshold),
	  f_if(d->pane_title, f_string(XTK_PROP_PANE_TITLE, d->pane_title)),
	};
	return (skip_model || xtk_items_nav(batch, target, d)) && EMIT_FIELDS(batch, target, fields);
}

static bool encode_canvas(XtkBatch *batch, XtkNodeRef target, XtkEl const *el, bool skip_model) {
	XtkCanvasDesc const *d = XTK_EL_DETAIL(el, XtkCanvasDesc);
	if (skip_model || !d) return true;
	if (!d->dl) return d->len == 0u || SET(f_bytes(XTK_PROP_CANVAS_DL, d->bytes, d->len));
	size_t need = xent_dl_encode(d->dl, NULL, 0u);
	if (need == 0u || need > UINT32_MAX) return false;
	uint8_t *buf = ( uint8_t * ) xtk_alloc(need);
	if (!buf) return false;
	bool ok = xent_dl_encode(d->dl, buf, need) == need && SET(f_bytes(XTK_PROP_CANVAS_DL, buf, need));
	xtk_alloc_free(buf);
	return ok;
}

static bool encode_shape_style(XtkBatch *batch, XtkNodeRef target, XtkShapeStyle const *s) {
	XtkField const fields [] = {
	  f_if(s->fill.rgba != 0u, f_color(XTK_PROP_SHAPE_FILL, s->fill)),
	  f_if(s->stroke.rgba != 0u, f_color(XTK_PROP_SHAPE_STROKE, s->stroke)),
	  f_if(s->fill_grad, f_bytes(XTK_PROP_SHAPE_FILL_GRAD, s->fill_grad, sizeof(*s->fill_grad))),
	  f_if(s->stroke_grad, f_bytes(XTK_PROP_SHAPE_STROKE_GRAD, s->stroke_grad, sizeof(*s->stroke_grad))),
	  f_if(s->ndash > 0u, f_bytes(XTK_PROP_STROKE_DASH_ARRAY, s->dashes, sizeof(*s->dashes) * s->ndash)),
	  f_f32(XTK_PROP_STROKE_WIDTH, s->stroke_width),
	  f_f32(XTK_PROP_STROKE_MITER_LIMIT, s->stroke_miter_limit),
	  f_if(s->start_cap != 0, f_enum(XTK_PROP_STROKE_START_CAP, s->start_cap)),
	  f_if(s->end_cap != 0, f_enum(XTK_PROP_STROKE_END_CAP, s->end_cap)),
	  f_if(s->dash_cap != 0, f_enum(XTK_PROP_STROKE_DASH_CAP, s->dash_cap)),
	  f_if(s->line_join != 0, f_enum(XTK_PROP_STROKE_JOIN, s->line_join)),
	  f_if(s->dash_offset != 0.0f, f_f32(XTK_PROP_STROKE_DASH_OFFSET, s->dash_offset)),
	  f_enum(XTK_PROP_SHAPE_STRETCH, s->stretch),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_shape_rect(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkRectDesc const *d = XTK_EL_DETAIL(el, XtkRectDesc);
	if (!d) d = &(XtkRectDesc) {0};
	XtkField const fields [] = {
	  f_if(d->rx != 0.0f, f_f32(XTK_PROP_RADIUS_X, d->rx)),
	  f_if(d->ry != 0.0f, f_f32(XTK_PROP_RADIUS_Y, d->ry)),
	};
	return encode_shape_style(batch, target, &d->style) && EMIT_FIELDS(batch, target, fields);
}

static bool encode_shape_ellipse(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkEllipseDesc const *d = XTK_EL_DETAIL(el, XtkEllipseDesc);
	return encode_shape_style(batch, target, d ? &d->style : &(XtkShapeStyle) {0});
}

static bool encode_shape_line(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkLineDesc const *d = XTK_EL_DETAIL(el, XtkLineDesc);
	if (!d) d = &(XtkLineDesc) {0};
	XtkField const fields [] = {
	  f_f32(XTK_PROP_LINE_X1, d->x1),
	  f_f32(XTK_PROP_LINE_Y1, d->y1),
	  f_f32(XTK_PROP_LINE_X2, d->x2),
	  f_f32(XTK_PROP_LINE_Y2, d->y2),
	};
	return encode_shape_style(batch, target, &d->style) && EMIT_FIELDS(batch, target, fields);
}

static bool encode_shape_poly(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkPolyDesc const *d = XTK_EL_DETAIL(el, XtkPolyDesc);
	if (!d) d = &(XtkPolyDesc) {0};
	XtkField const fields [] = {
	  f_if(d->fill_rule != 0, f_enum(XTK_PROP_FILL_RULE, d->fill_rule)),
	  f_if(d->npoint != 0u, f_bytes(XTK_PROP_SHAPE_POINTS, d->points, sizeof(*d->points) * d->npoint)),
	};
	return encode_shape_style(batch, target, &d->style) && EMIT_FIELDS(batch, target, fields);
}

static bool encode_shape_path(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkPathDesc const *d = XTK_EL_DETAIL(el, XtkPathDesc);
	return encode_shape_style(batch, target, d ? &d->style : &(XtkShapeStyle) {0})
	    && EMIT_FIELDS(batch, target, (XtkField const []) {f_text(XTK_PROP_PATH_DATA, XTK_EL_DATA(el)->text)});
}

static bool encode_fonticon(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkFontIconDesc const *d = XTK_EL_DETAIL(el, XtkFontIconDesc);
	if (!d) d = &(XtkFontIconDesc) {0};
	XtkField const fields [] = {
	  f_text(XTK_PROP_ICON, XTK_EL_DATA(el)->text),
	  f_text(XTK_PROP_FONT_FAMILY, d->font_family),
	  f_if(d->color.rgba != 0u, f_color(XTK_PROP_FOREGROUND, d->color)),
	  f_if(d->size != 0.0f, f_f32(XTK_PROP_FONT_SIZE, d->size > 0.0f ? d->size : 0.0f)),
	  f_if(d->weight != 0, f_enum(XTK_PROP_FONT_WEIGHT, d->weight)),
	  f_if(d->mirrored_when_rtl, f_bool(XTK_PROP_MIRROR_RTL, true)),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_frame(XtkBatch *batch, XtkNodeRef target, XtkEl const *el) {
	XtkFrameDesc const *d = XTK_EL_DETAIL(el, XtkFrameDesc);
	if (!d) d = &(XtkFrameDesc) {0};
	XtkField const fields [] = {
	  f_enum(XTK_PROP_FRAME_TRANSITION, d->transition),
	  f_bool(XTK_PROP_FRAME_BACK, d->is_back),
	  f_if(d->page_key != 0, f_i32(XTK_PROP_FRAME_PAGE_KEY, d->page_key)),
	};
	return EMIT_FIELDS(batch, target, fields);
}

static bool encode_props(XtkBatch *batch, XtkNodeRef target, XtkEl const *el, bool skip_model) {
	typedef bool             (*Encode)(XtkBatch *, XtkNodeRef, XtkEl const *);
	typedef bool             (*EncodeModel)(XtkBatch *, XtkNodeRef, XtkEl const *, bool);
	static EncodeModel const with_model [XTK_CTRL_TYPE_COUNT] = {
	  [XTK_CTRL_LIST]       = encode_list_host,
	  [XTK_CTRL_LISTBOX]    = encode_list_host,
	  [XTK_CTRL_GRIDVIEW]   = encode_list_host,
	  [XTK_CTRL_REPEATER]   = encode_list_host,
	  [XTK_CTRL_ITEMSVIEW]  = encode_list_host,
	  [XTK_CTRL_SUGGEST]    = encode_suggest,
	  [XTK_CTRL_TABS]       = encode_tabs,
	  [XTK_CTRL_COMBO]      = encode_combo,
	  [XTK_CTRL_LOOPING]    = encode_looping,
	  [XTK_CTRL_SELECTOR]   = encode_selector_bar,
	  [XTK_CTRL_SEGMENTED]  = encode_segmented,
	  [XTK_CTRL_BREADCRUMB] = encode_breadcrumb,
	  [XTK_CTRL_TREE]       = encode_tree,
	  [XTK_CTRL_NAV]        = encode_nav,
	  [XTK_CTRL_CANVAS]     = encode_canvas,
	};
	static Encode const plain [XTK_CTRL_TYPE_COUNT] = {
	  [XTK_CTRL_BUTTON]           = encode_button,
	  [XTK_CTRL_REPEAT]           = encode_button,
	  [XTK_CTRL_SPLIT]            = encode_split_button,
	  [XTK_CTRL_TOGGLESPLIT]      = encode_split_button,
	  [XTK_CTRL_DROPDOWN]         = encode_dropdown,
	  [XTK_CTRL_LINK]             = encode_link,
	  [XTK_CTRL_MENUITEM]         = encode_menu_item,
	  [XTK_CTRL_FLYOUT]           = encode_menufly,
	  [XTK_CTRL_MENUFLY]          = encode_menufly,
	  [XTK_CTRL_TOOLTIP]          = encode_tooltip,
	  [XTK_CTRL_CHECKBOX]         = encode_checkbox,
	  [XTK_CTRL_RADIO]            = encode_radio,
	  [XTK_CTRL_SWITCH]           = encode_switch,
	  [XTK_CTRL_SLIDER]           = encode_slider,
	  [XTK_CTRL_SCROLLBAR]        = encode_scroll_bar,
	  [XTK_CTRL_COLHEADER]        = encode_colheader,
	  [XTK_CTRL_COLITEM]          = encode_colitem,
	  [XTK_CTRL_COMMANDBAR]       = encode_commandbar,
	  [XTK_CTRL_APPBARBUTTON]     = encode_appbar,
	  [XTK_CTRL_APPBARTOGGLE]     = encode_appbar,
	  [XTK_CTRL_APPBARSEP]        = encode_appbar,
	  [XTK_CTRL_APPBARELEMENT]    = encode_appbar,
	  [XTK_CTRL_SCROLL]           = encode_scroll,
	  [XTK_CTRL_TEXTBOX]          = encode_textbox,
	  [XTK_CTRL_PASSWORD]         = encode_password,
	  [XTK_CTRL_NUMBER]           = encode_number,
	  [XTK_CTRL_IMAGE]            = encode_image,
	  [XTK_CTRL_BADGE]            = encode_badge,
	  [XTK_CTRL_PROGRESS]         = encode_progress,
	  [XTK_CTRL_PROGRESSRING]     = encode_progress,
	  [XTK_CTRL_TEXT]             = encode_text,
	  [XTK_CTRL_LISTITEM]         = encode_list_item,
	  [XTK_CTRL_EXPANDER]         = encode_expander,
	  [XTK_CTRL_INFOBAR]          = encode_info_bar,
	  [XTK_CTRL_DIALOG]           = encode_dialog,
	  [XTK_CTRL_TEACHTIP]         = encode_teaching_tip,
	  [XTK_CTRL_REFRESH]          = encode_refresh,
	  [XTK_CTRL_FLIP]             = encode_flip,
	  [XTK_CTRL_PIPS]             = encode_pips,
	  [XTK_CTRL_RADIOGROUP]       = encode_radio_buttons,
	  [XTK_CTRL_SETTINGSCARD]     = encode_settings_card,
	  [XTK_CTRL_SETTINGSEXPANDER] = encode_settings_expander,
	  [XTK_CTRL_RATING]           = encode_rating,
	  [XTK_CTRL_TREEITEM]         = encode_tree_item,
	  [XTK_CTRL_AVATAR]           = encode_person_picture,
	  [XTK_CTRL_PAGER]            = encode_pager,
	  [XTK_CTRL_SPLITVIEW]        = encode_split_view,
	  [XTK_CTRL_TITLEBAR]         = encode_title_bar,
	  [XTK_CTRL_DATEPICKER]       = xtk_encode_datepicker,
	  [XTK_CTRL_TIMEPICKER]       = xtk_encode_timepicker,
	  [XTK_CTRL_CALENDAR]         = xtk_encode_calendar,
	  [XTK_CTRL_COLORPICKER]      = xtk_encode_colorpicker,
	  [XTK_CTRL_CONTAINER]        = encode_dragdrop,
	  [XTK_CTRL_FRAME]            = encode_frame,
	  [XTK_CTRL_FONTICON]         = encode_fonticon,
	  [XTK_CTRL_RECTANGLE]        = encode_shape_rect,
	  [XTK_CTRL_ELLIPSE]          = encode_shape_ellipse,
	  [XTK_CTRL_LINE]             = encode_shape_line,
	  [XTK_CTRL_POLYLINE]         = encode_shape_poly,
	  [XTK_CTRL_POLYGON]          = encode_shape_poly,
	  [XTK_CTRL_PATH]             = encode_shape_path,
	};
	if (!encode_common(batch, target, el) || !encode_stack(batch, target, el)) return false;
	XtkCtrlType type     = XTK_EL_DATA(el)->type;
	bool        own_text = type == XTK_CTRL_IMAGE
	                    || type == XTK_CTRL_RATING
	                    || type == XTK_CTRL_COMBO
	                    || type == XTK_CTRL_TEXTBOX
	                    || type == XTK_CTRL_PASSWORD
	                    || type == XTK_CTRL_SUGGEST;
	char const *text     = XTK_EL_DATA(el)->text;
	if (!own_text && text && xtk_catalog_ctrlprop(type, XTK_PROP_TEXT) && !SET(f_string(XTK_PROP_TEXT, text)))
		return false;
	if (type >= XTK_CTRL_TYPE_COUNT) return true;
	if (with_model [type]) return with_model [type](batch, target, el, skip_model);
	return !plain [type] || plain [type](batch, target, el);
}

typedef struct ModelVerSlot {
	uint16_t size;
	uint16_t off;
} ModelVerSlot;

#define VER_SLOT(T) {( uint16_t ) sizeof(T), ( uint16_t ) offsetof(T, version)}

XtkModelVer xtk_el_modelver(XtkEl const *el) {
	static ModelVerSlot const kVerSlots [XTK_CTRL_TYPE_COUNT] = {
	  [XTK_CTRL_LIST]       = VER_SLOT(XtkListDesc),
	  [XTK_CTRL_LISTBOX]    = VER_SLOT(XtkListDesc),
	  [XTK_CTRL_GRIDVIEW]   = VER_SLOT(XtkListDesc),
	  [XTK_CTRL_REPEATER]   = VER_SLOT(XtkListDesc),
	  [XTK_CTRL_ITEMSVIEW]  = VER_SLOT(XtkListDesc),
	  [XTK_CTRL_TREE]       = VER_SLOT(XtkTreeDesc),
	  [XTK_CTRL_NAV]        = VER_SLOT(XtkNavDesc),
	  [XTK_CTRL_COMBO]      = VER_SLOT(XtkComboDesc),
	  [XTK_CTRL_LOOPING]    = VER_SLOT(XtkLoopingDesc),
	  [XTK_CTRL_SUGGEST]    = VER_SLOT(XtkAutoSuggestDesc),
	  [XTK_CTRL_TABS]       = VER_SLOT(XtkTabViewDesc),
	  [XTK_CTRL_SELECTOR]   = VER_SLOT(XtkSelectorBarDesc),
	  [XTK_CTRL_SEGMENTED]  = VER_SLOT(XtkSegmentedDesc),
	  [XTK_CTRL_BREADCRUMB] = VER_SLOT(XtkBreadcrumbDesc),
	  [XTK_CTRL_CANVAS]     = VER_SLOT(XtkCanvasDesc),
	};
	if (!el) return (XtkModelVer) {0};
	XtkCtrlType  type   = XTK_EL_DATA(el)->type;
	ModelVerSlot s      = type < XTK_CTRL_TYPE_COUNT ? kVerSlots [type] : (ModelVerSlot) {0};
	void const  *detail = s.size ? xtk_el_detail(el, s.size) : NULL;
	if (!detail) return (XtkModelVer) {0};
	XtkModelVer ver;
	memcpy(&ver, ( char const * ) detail + s.off, sizeof(ver));
	return ver;
}

#undef VER_SLOT

bool xtk_encode_propsview(XtkBatch *batch, XtkNodeRef target, XtkEl const *el, bool skip_model) {
	if (!encode_props(batch, target, el, skip_model)) return false;
	XtkElState const *data = XTK_EL_DATA(el);
	if (data->type < XTK_CTRL_ID_COMPONENT_BASE || !data->component_props_size) return true;
	return SET(f_bytes(XTK_PROP_COMPONENT_PROPS, data->component_props, data->component_props_size));
}

/* Set after creation, these are state transitions and reach subscribers as opening or closing events. */
static bool create_state(XtkEl const *el, XtkPropPatch *out) {
	switch (XTK_EL_DATA(el)->type) {
	case XTK_CTRL_NAV :
		out->id = XTK_PROP_DISPLAY_MODE;
		out->value
		  = (XtkValue) {.kind = XTK_VALUE_ENUM, .u.u32 = ( uint32_t ) XTK_EL_DETAIL(el, XtkNavDesc)->pane_mode};
		return true;
	case XTK_CTRL_SPLITVIEW :
		out->id    = XTK_PROP_OPEN;
		out->value = (XtkValue) {.kind = XTK_VALUE_BOOL, .u.b = XTK_EL_DETAIL(el, XtkSplitViewDesc)->pane_open};
		return true;
	case XTK_CTRL_EXPANDER :
		out->id    = XTK_PROP_EXPANDED;
		out->value = (XtkValue) {.kind = XTK_VALUE_BOOL, .u.b = XTK_EL_DETAIL(el, XtkExpanderDesc)->expanded};
		return true;
	case XTK_CTRL_SETTINGSEXPANDER :
		out->id    = XTK_PROP_EXPANDED;
		out->value = (XtkValue) {.kind = XTK_VALUE_BOOL, .u.b = XTK_EL_DETAIL(el, XtkSettingsExpanderDesc)->expanded};
		return true;
	default : return false;
	}
}

static bool create_patch(XtkEl const *el, XtkPropPatch *out) {
	XtkElState const *data = XTK_EL_DATA(el);
	*out                   = (XtkPropPatch) {0};
	if (data->type < XTK_CTRL_ID_COMPONENT_BASE) return create_state(el, out);
	if (data->component_props_size == 0u) return false;
	out->id                 = XTK_PROP_COMPONENT_PROPS;
	out->value.kind         = XTK_VALUE_BYTES;
	out->value.u.bytes.data = ( uint8_t * ) ( uintptr_t ) data->component_props;
	out->value.u.bytes.len  = data->component_props_size;
	return true;
}

bool xtk_encode_create(XtkBatch *batch, XtkNodeRef parent, XtkNodeRef before, XtkEl const *el, XtkLocalId *out_local) {
	XtkPropPatch patch;
	bool         has_patch = create_patch(el, &patch);
	XtkLocalId   local
	  = xtk_batch_create(batch, XTK_EL_DATA(el)->type, parent, before, has_patch ? &patch : NULL, has_patch ? 1u : 0u);
	if (local == XTK_LOCAL_INVALID) return false;
	if (!encode_props(batch, xtk_ref_local(local), el, false)) return false;
	*out_local = local;
	return true;
}

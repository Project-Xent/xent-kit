#include "xtk_internal.h"
#include "xtk/xtk_alloc.h"

#include <math.h>
#include <string.h>

static XtkEl *stack(XtkUi *ui, XtkCtrlType type, bool row, XtkStackDesc desc, XtkEl *children []) {
	XtkEl *el = xtk_el_new(ui, type, NULL);
	if (!el) return NULL;
	XTK_EL_DATA(el)->stack_row = row;
	if (!XTK_EL_STORE(el, desc)) return NULL;
	xtk_el_adopt(ui, el, children);
	return el;
}

XtkEl *xtk_column(XtkUi *ui, XtkStackDesc desc, XtkEl *children []) {
	return stack(ui, XTK_CTRL_CONTAINER, false, desc, children);
}

XtkEl *xtk_row(XtkUi *ui, XtkStackDesc desc, XtkEl *children []) {
	return stack(ui, XTK_CTRL_CONTAINER, true, desc, children);
}

XtkEl *xtk_card(XtkUi *ui, XtkStackDesc desc, XtkEl *children []) {
	XentInsets const none = {0};
	if (memcmp(&desc.padding, &none, sizeof(none)) == 0) desc.padding = (XentInsets) {16.0f, 16.0f, 16.0f, 16.0f};
	if (desc.gap == 0.0f) desc.gap = 8.0f;
	return stack(ui, XTK_CTRL_CARD, false, desc, children);
}

XtkEl *xtk_dragdrop(XtkUi *ui, XtkDragDropDesc desc, XtkEl *child) {
	XtkEl *el = xtk_el_new(ui, XTK_CTRL_CONTAINER, NULL);
	if (!el) return NULL;
	desc.drag_text           = xtk_strdup(ui, desc.drag_text);
	desc.drag_files          = xtk_strdup(ui, desc.drag_files);
	XtkDragDropDetail detail = {.stack = {.align = XENT_FLEX_ALIGN_STRETCH}, .dnd = desc};
	if (!XTK_EL_STORE(el, detail)) return NULL;
	xtk_el_adopt(ui, el, xtk_kids(child));
	return el;
}

XtkEl *xtk_scroll(XtkUi *ui, XtkScrollDesc desc, XtkEl *children []) {
	XtkEl *el = xtk_el_new(ui, XTK_CTRL_SCROLL, NULL);
	if (!el) return NULL;
	XtkScrollDetail detail = {
	  .stack  = {.fill = true, .align = XENT_FLEX_ALIGN_STRETCH},
	  .scroll = desc,
	};
	if (!XTK_EL_STORE(el, detail)) return NULL;
	xtk_el_adopt(ui, el, children);
	return el;
}

XtkEl *xtk_colheader(XtkUi *ui, XtkEl *children []) {
	XtkEl *el = xtk_el_new(ui, XTK_CTRL_COLHEADER, NULL);
	if (el) xtk_el_adopt(ui, el, children);
	return el;
}

XtkEl *xtk_colheader_scroll(XtkEl *colheader, float x, XtkMsg scroll) {
	if (!colheader) return NULL;
	XtkScrollDesc desc = {.x = x, .y = NAN, .scroll = scroll};
	return XTK_EL_STORE(colheader, desc) ? colheader : NULL;
}

XtkEl *xtk_colitem(XtkUi *ui, char const *label, XtkColItemDesc desc) {
	XtkEl *el = xtk_el_new(ui, XTK_CTRL_COLITEM, label);
	if (!el) return NULL;
	if (desc.width <= 0.0f) desc.width = 200.0f;
	if (desc.min_width <= 0.0f) desc.min_width = 50.0f;
	if (desc.max_width <= 0.0f) desc.max_width = 800.0f;
	return XTK_EL_STORE(el, desc) ? el : NULL;
}

XtkEl *xtk_colitem_content(XtkUi *ui, char const *label, XtkColItemDesc desc, XtkEl *child) {
	XtkEl *el = xtk_colitem(ui, label, desc);
	if (el && child) xtk_el_adopt(ui, el, xtk_kids(child));
	return el;
}

XtkEl *xtk_commandbar(XtkUi *ui, XtkCommandBarDesc desc, XtkEl *children []) {
	XtkEl *el = xtk_el_new(ui, XTK_CTRL_COMMANDBAR, NULL);
	if (!el || !XTK_EL_STORE(el, desc)) return NULL;
	xtk_el_adopt(ui, el, children);
	return el;
}

static XtkEl *appbar(XtkUi *ui, XtkCtrlType type, char const *label, XtkAppBarDesc desc) {
	XtkEl *el = xtk_el_new(ui, type, label);
	if (!el) return NULL;
	desc.icon  = xtk_strdup(ui, desc.icon);
	desc.accel = xtk_strdup(ui, desc.accel);
	return XTK_EL_STORE(el, desc) ? el : NULL;
}

XtkEl *xtk_appbarbutton(XtkUi *ui, char const *label, XtkAppBarDesc desc) {
	XtkMenuItemDesc const *items = desc.items;
	int                    nitem = desc.nitem;
	XtkMenuFlyoutDesc      fdesc = desc.flyout;
	desc.items                   = NULL;
	desc.nitem                   = 0;
	XtkEl *el                    = appbar(ui, XTK_CTRL_APPBARBUTTON, label, desc);
	if (!el || nitem <= 0 || !items) return el;
	XtkEl *flyout = xtk_menufly_ex(ui, items, nitem, fdesc);
	return flyout && xtk_el_setchildren(el, &flyout, 1) ? el : NULL;
}

XtkEl *xtk_appbartoggle(XtkUi *ui, char const *label, XtkAppBarDesc desc) {
	return appbar(ui, XTK_CTRL_APPBARTOGGLE, label, desc);
}

XtkEl *xtk_appbarsep(XtkUi *ui, XtkAppBarDesc desc) { return appbar(ui, XTK_CTRL_APPBARSEP, NULL, desc); }

XtkEl *xtk_appbarelement(XtkUi *ui, XtkAppBarDesc desc, XtkEl *child) {
	XtkEl *el = appbar(ui, XTK_CTRL_APPBARELEMENT, NULL, desc);
	if (el && child) xtk_el_adopt(ui, el, xtk_kids(child));
	return el;
}

XtkEl *xtk_expander(XtkUi *ui, char const *header, XtkExpanderDesc desc, XtkEl *children []) {
	XtkEl *el = xtk_el_new(ui, XTK_CTRL_EXPANDER, header);
	if (!el) return NULL;
	if (!XTK_EL_STORE(el, desc)) return NULL;
	xtk_el_adopt(ui, el, children);
	return el;
}

XtkEl *xtk_settingscard(XtkUi *ui, char const *header, XtkSettingsCardDesc desc, XtkEl *children []) {
	XtkEl *el = xtk_el_new(ui, XTK_CTRL_SETTINGSCARD, header);
	if (!el) return NULL;
	desc.icon        = xtk_strdup(ui, desc.icon);
	desc.description = xtk_strdup(ui, desc.description);
	desc.action_icon = xtk_strdup(ui, desc.action_icon);
	desc.action_tip  = xtk_strdup(ui, desc.action_tip);
	if (!XTK_EL_STORE(el, desc)) return NULL;
	xtk_el_adopt(ui, el, children);
	return el;
}

XtkEl *xtk_settingsexpander(XtkUi *ui, char const *header, XtkSettingsExpanderDesc desc, XtkEl *children []) {
	XtkEl *el = xtk_el_new(ui, XTK_CTRL_SETTINGSEXPANDER, header);
	if (!el) return NULL;
	desc.icon        = xtk_strdup(ui, desc.icon);
	desc.description = xtk_strdup(ui, desc.description);
	if (!XTK_EL_STORE(el, desc)) return NULL;
	xtk_el_adopt(ui, el, children);
	return el;
}

XtkEl *xtk_settings_slot(XtkUi *ui, XtkSettingsSlot slot, XtkEl *child) {
	return child ? xtk_nav_slot(ui, ( XtkNavSlot ) slot, child) : NULL;
}

static bool nav_dup_items(XtkUi *ui, XtkNavDesc *desc) {
	if (desc->nitem < 0 || !desc->items) {
		desc->items = NULL;
		desc->nitem = 0;
		return true;
	}
	if (xtk_model_vervalid(desc->version)) return true;
	XtkNavItemDesc *items
	  = ( XtkNavItemDesc * ) xtk_arena_alloc(xtk_ui_arena(ui), sizeof(XtkNavItemDesc) * ( size_t ) desc->nitem);
	if (!items) return false;
	for (int i = 0; i < desc->nitem; i++) {
		items [i]            = desc->items [i];
		items [i].icon       = xtk_strdup(ui, items [i].icon);
		items [i].label      = xtk_strdup(ui, items [i].label);
		items [i].badge_icon = items [i].has_badge ? xtk_strdup(ui, items [i].badge_icon) : NULL;
	}
	desc->items = items;
	return true;
}

XtkEl *xtk_nav(XtkUi *ui, XtkNavDesc desc, XtkEl *children []) {
	XtkEl *el = xtk_el_new(ui, XTK_CTRL_NAV, NULL);
	if (!el || !nav_dup_items(ui, &desc)) return NULL;
	desc.app_title  = xtk_strdup(ui, desc.app_title);
	desc.pane_title = xtk_strdup(ui, desc.pane_title);
	if (!XTK_EL_STORE(el, desc)) return NULL;
	xtk_el_adopt(ui, el, children);
	return el;
}

XtkEl *xtk_nav_slot(XtkUi *ui, XtkNavSlot slot, XtkEl *child) {
	XtkEl *el = xtk_el_new(ui, XTK_CTRL_NAVSLOT, NULL);
	if (!el) return NULL;
	if (slot != XTK_NAV_SLOT_CONTENT) XTK_EL_DATA(el)->nav_slot = ( uint8_t ) slot;
	if (child) xtk_el_adopt(ui, el, xtk_kids(child));
	return el;
}

XtkEl *xtk_nav_headertemplate(XtkUi *ui, void const *header, XtkNavHeaderTemplate render) {
	if (!header || !render) return NULL;
	XtkEl *content = render(ui, header);
	return content ? xtk_nav_slot(ui, XTK_NAV_SLOT_PAGE_HEADER, content) : NULL;
}

XtkEl *xtk_refresh(XtkUi *ui, XtkRefreshDesc desc, XtkEl *children []) {
	XtkEl *el = xtk_el_new(ui, XTK_CTRL_REFRESH, NULL);
	if (!el) return NULL;
	if (!XTK_EL_STORE(el, desc)) return NULL;
	xtk_el_adopt(ui, el, children);
	return el;
}

XtkEl *xtk_frame(XtkUi *ui, XtkFrameDesc desc, XtkEl *child) {
	XtkEl *el = xtk_el_new(ui, XTK_CTRL_FRAME, NULL);
	if (!el) return NULL;
	if (!XTK_EL_STORE(el, desc)) return NULL;
	if (child) xtk_el_adopt(ui, el, xtk_kids(child));
	return el;
}

XtkNavTransitionKind xtk_nav_transition(int prev_index, int next_index, XtkNavPaneMode mode) {
	if (mode != XTK_NAV_PANE_TOP || prev_index < 0 || next_index < 0 || prev_index == next_index)
		return XTK_NAV_TRANSITION_ENTRANCE;
	return next_index > prev_index ? XTK_NAV_TRANSITION_SLIDE_RIGHT : XTK_NAV_TRANSITION_SLIDE_LEFT;
}

static bool framestack_push(XtkFrameStack *stack, XtkFrameEntry entry) {
	int32_t at = stack->count > 0 ? stack->current + 1 : 0;
	if (at >= stack->capacity) {
		if (stack->capacity > INT32_MAX / 2) return false;
		int32_t        capacity = stack->capacity > 0 ? stack->capacity * 2 : 16;
		XtkFrameEntry *entries  = xtk_alloc_resize(stack->entries, sizeof(*entries) * ( size_t ) capacity);
		if (!entries) return false;
		stack->entries  = entries;
		stack->capacity = capacity;
	}
	stack->entries [at] = entry;
	stack->current      = at;
	stack->count        = at + 1;
	stack->is_back      = false;
	return true;
}

bool xtk_framestack_init(XtkFrameStack *stack, int32_t initial_key) {
	if (!stack) return false;
	*stack = (XtkFrameStack) {0};
	return framestack_push(stack, (XtkFrameEntry) {.page_key = initial_key, .transition = XTK_NAV_TRANSITION_SUPPRESS});
}

void xtk_framestack_free(XtkFrameStack *stack) {
	if (!stack) return;
	xtk_alloc_free(stack->entries);
	*stack = (XtkFrameStack) {0};
}

bool xtk_framestack_navigate(XtkFrameStack *stack, int32_t page_key, XtkNavTransitionKind transition) {
	if (!stack || (stack->count > 0 && stack->entries [stack->current].page_key == page_key)) return false;
	return framestack_push(stack, (XtkFrameEntry) {.page_key = page_key, .transition = transition});
}

bool xtk_framestack_goback(XtkFrameStack *stack) {
	if (!xtk_framestack_cangoback(stack)) return false;
	XtkNavTransitionKind transition              = stack->entries [stack->current].transition;
	stack->entries [--stack->current].transition = transition;
	stack->is_back                               = true;
	return true;
}

bool xtk_framestack_goforward(XtkFrameStack *stack) {
	if (!xtk_framestack_cangoforward(stack)) return false;
	stack->current++;
	stack->is_back = false;
	return true;
}

bool    xtk_framestack_cangoback(XtkFrameStack const *stack) { return xtk_framestack_backdepth(stack) > 0; }

bool    xtk_framestack_cangoforward(XtkFrameStack const *stack) { return xtk_framestack_forwarddepth(stack) > 0; }

int32_t xtk_framestack_backdepth(XtkFrameStack const *stack) { return stack ? stack->current : 0; }

int32_t xtk_framestack_forwarddepth(XtkFrameStack const *stack) {
	return stack && stack->count > 0 ? stack->count - 1 - stack->current : 0;
}

XtkFrameDesc xtk_framestack_desc(XtkFrameStack const *stack) {
	if (!stack || stack->count == 0) return (XtkFrameDesc) {.transition = XTK_NAV_TRANSITION_SUPPRESS};
	XtkFrameEntry current = stack->entries [stack->current];
	return (XtkFrameDesc) {.transition = current.transition, .is_back = stack->is_back, .page_key = current.page_key};
}

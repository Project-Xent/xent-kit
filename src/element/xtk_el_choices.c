#include "xtk_internal.h"

#include <float.h>
#include <string.h>

static XtkEl *menu_item_el(XtkUi *ui, XtkMenuItemDesc const *desc);

static bool   menu_item_kids(XtkUi *ui, XtkEl *el, XtkMenuItemDesc const *items, int count) {
	if (count <= 0 || !items) return true;
	XtkEl **kids = ( XtkEl ** ) xtk_arena_alloc(xtk_ui_arena(ui), sizeof(*kids) * ( size_t ) count);
	if (!kids) return false;
	for (int i = 0; i < count; i++) {
		kids [i] = menu_item_el(ui, &items [i]);
		if (!kids [i]) return false;
	}
	return xtk_el_setchildren(el, kids, count);
}

static XtkEl *menu_item_el(XtkUi *ui, XtkMenuItemDesc const *desc) {
	XtkEl *el = xtk_el_new(ui, XTK_CTRL_MENUITEM, desc->label);
	if (!el) return NULL;
	XtkMenuItemDetail detail = {
	  .icon       = xtk_strdup(ui, desc->icon),
	  .accel      = xtk_strdup(ui, desc->accel),
	  .group_name = xtk_strdup(ui, desc->group_name),
	  .kind       = desc->kind,
	  .checked    = desc->checked,
	  .disabled   = desc->disabled,
	  .click      = desc->click,
	};
	if (!XTK_EL_STORE(el, detail)) return NULL;
	return menu_item_kids(ui, el, desc->items, desc->nitem) ? el : NULL;
}

static XtkEl *menu_flyout_el(
  XtkUi *ui, char const *title, XtkMenuItemDesc const *items, int count, XtkMenuFlyoutDesc const *fly_desc
) {
	XtkEl *flyout = xtk_el_new(ui, XTK_CTRL_MENUFLY, title);
	if (!flyout) return NULL;
	XtkMenuFlyoutDesc desc = fly_desc ? *fly_desc : (XtkMenuFlyoutDesc) {0};
	if (!XTK_EL_STORE(flyout, desc)) return NULL;
	XtkEl **children
	  = ( XtkEl ** ) xtk_arena_alloc(xtk_ui_arena(ui), sizeof(*children) * ( size_t ) (count ? count : 1));
	if (!children) return NULL;
	for (int i = 0; i < count; i++) {
		children [i] = menu_item_el(ui, &items [i]);
		if (!children [i]) return NULL;
	}
	return xtk_el_setchildren(flyout, children, count) ? flyout : NULL;
}

XtkEl *xtk_menufly_ex(XtkUi *ui, XtkMenuItemDesc const *items, int count, XtkMenuFlyoutDesc desc) {
	if (!ui) return NULL;
	if (count < 0 || !items) count = 0;
	return menu_flyout_el(ui, NULL, items, count, &desc);
}

XtkEl *xtk_menufly(XtkUi *ui, XtkMenuItemDesc const *items, int count) {
	return xtk_menufly_ex(ui, items, count, (XtkMenuFlyoutDesc) {0});
}

XtkEl *xtk_context_menu_ex(XtkUi *ui, XtkEl *target, XtkMenuItemDesc const *items, int count, XtkMenuFlyoutDesc desc) {
	if (!ui || !target) return target;
	XtkEl *flyout = xtk_menufly_ex(ui, items, count, desc);
	if (!flyout) return NULL;
	XtkElState const *tdata = XTK_EL_DATA(target);
	if (tdata && tdata->child_count > 0 && XTK_EL_DATA(xtk_el_child(target, 0))->key.kind != XTK_KEY_NONE)
		xtk_keyed(ui, "__xtk_context_menu", flyout);
	return xtk_el_appendchild(target, flyout) ? target : NULL;
}

XtkEl *xtk_context_menu(XtkUi *ui, XtkEl *target, XtkMenuItemDesc const *items, int count) {
	return xtk_context_menu_ex(ui, target, items, count, (XtkMenuFlyoutDesc) {0});
}

static bool dup_string_items(XtkUi *ui, char const *const **items, int *count, XtkModelVer version) {
	if (*count <= 0 || !*items) {
		*items = NULL;
		*count = 0;
		return true;
	}
	if (xtk_model_vervalid(version)) return true;
	char const **copy = ( char const ** ) xtk_arena_alloc(xtk_ui_arena(ui), sizeof(char *) * ( size_t ) *count);
	if (!copy) return false;
	for (int i = 0; i < *count; i++) copy [i] = xtk_strdup(ui, (*items) [i]);
	*items = copy;
	return true;
}

XtkEl *xtk_combo(XtkUi *ui, char const *placeholder, XtkComboDesc desc) {
	XtkEl *el = xtk_el_new(ui, XTK_CTRL_COMBO, placeholder);
	if (!el) return NULL;
	if (!dup_string_items(ui, &desc.items, &desc.nitem, desc.version)) return NULL;
	desc.content     = xtk_strdup(ui, desc.content);
	desc.header      = xtk_strdup(ui, desc.header);
	desc.description = xtk_strdup(ui, desc.description);
	if (!XTK_EL_STORE(el, desc)) return NULL;
	return el;
}

XtkEl *xtk_looping_selector(XtkUi *ui, XtkLoopingDesc desc) {
	XtkEl *el = xtk_el_new(ui, XTK_CTRL_LOOPING, NULL);
	if (!el) return NULL;
	if (!dup_string_items(ui, &desc.items, &desc.nitem, desc.version)) return NULL;
	if (!XTK_EL_STORE(el, desc)) return NULL;
	return el;
}

XtkEl *xtk_number(XtkUi *ui, XtkNumberDesc desc) {
	XtkEl *el = xtk_el_new(ui, XTK_CTRL_NUMBER, NULL);
	if (!el) return NULL;
	if (desc.max == 0.0 && desc.min == 0.0) {
		desc.min = -DBL_MAX;
		desc.max = DBL_MAX;
	}
	if (desc.step == 0.0) desc.step = 1.0;
	if (desc.large_step == 0.0) desc.large_step = 10.0;
	desc.placeholder = xtk_strdup(ui, desc.placeholder);
	desc.header      = xtk_strdup(ui, desc.header);
	desc.description = xtk_strdup(ui, desc.description);
	if (!XTK_EL_STORE(el, desc)) return NULL;
	return el;
}

static XtkMenuItemDesc const *menu_items_dup(XtkUi *ui, XtkMenuItemDesc const *items, int count) {
	XtkMenuItemDesc *copy = ( XtkMenuItemDesc * ) xtk_arena_alloc(
	  xtk_ui_arena(ui), sizeof(XtkMenuItemDesc) * ( size_t ) (count ? count : 1)
	);
	if (!copy) return NULL;
	for (int i = 0; i < count; i++) {
		copy [i]            = items [i];
		copy [i].label      = xtk_strdup(ui, copy [i].label);
		copy [i].icon       = xtk_strdup(ui, copy [i].icon);
		copy [i].accel      = xtk_strdup(ui, copy [i].accel);
		copy [i].group_name = xtk_strdup(ui, copy [i].group_name);
		if (copy [i].nitem <= 0 || !copy [i].items) {
			copy [i].items = NULL;
			copy [i].nitem = 0;
			continue;
		}
		copy [i].items = menu_items_dup(ui, copy [i].items, copy [i].nitem);
		if (!copy [i].items) return NULL;
	}
	return copy;
}

XtkEl *xtk_dropdown(XtkUi *ui, char const *label, XtkDropdownDesc desc) {
	XtkEl *el = xtk_el_new(ui, XTK_CTRL_DROPDOWN, label);
	if (!el) return NULL;
	desc.icon = xtk_strdup(ui, desc.icon);
	if (desc.nitem < 0) desc.nitem = 0;
	desc.items = menu_items_dup(ui, desc.items, desc.nitem);
	if (!desc.items || !XTK_EL_STORE(el, desc)) return NULL;
	XtkEl *flyout = menu_flyout_el(ui, NULL, desc.items, desc.nitem, &desc.flyout);
	if (!flyout || !xtk_el_setchildren(el, &flyout, 1)) return NULL;
	return el;
}

static XtkEl *split_el(XtkUi *ui, XtkCtrlType type, char const *label, XtkSplitDesc desc) {
	XtkEl *el = xtk_el_new(ui, type, label);
	if (!el) return NULL;
	desc.icon = xtk_strdup(ui, desc.icon);
	if (desc.nitem < 0) desc.nitem = 0;
	desc.items = menu_items_dup(ui, desc.items, desc.nitem);
	if (desc.nitem > 0 && !desc.items) return NULL;
	if (!XTK_EL_STORE(el, desc)) return NULL;
	XtkEl *flyout = menu_flyout_el(ui, NULL, desc.items, desc.nitem, &desc.flyout);
	if (!flyout || !xtk_el_setchildren(el, &flyout, 1)) return NULL;
	return el;
}

XtkEl *xtk_split(XtkUi *ui, char const *label, XtkSplitDesc desc) { return split_el(ui, XTK_CTRL_SPLIT, label, desc); }

XtkEl *xtk_togglesplit(XtkUi *ui, char const *label, XtkSplitDesc desc) {
	return split_el(ui, XTK_CTRL_TOGGLESPLIT, label, desc);
}

XtkEl *xtk_radiogroup(XtkUi *ui, XtkRadioButtonsDesc desc) {
	XtkEl *el = xtk_el_new(ui, XTK_CTRL_RADIOGROUP, NULL);
	if (!el) return NULL;
	desc.header = xtk_strdup(ui, desc.header);
	if (desc.nitem < 0) desc.nitem = 0;
	XtkRadioItem *items = ( XtkRadioItem * ) xtk_arena_alloc(
	  xtk_ui_arena(ui), sizeof(XtkRadioItem) * ( size_t ) (desc.nitem ? desc.nitem : 1)
	);
	if (!items) return NULL;
	for (int i = 0; i < desc.nitem; i++) {
		items [i]       = desc.items [i];
		items [i].label = xtk_strdup(ui, desc.items [i].label);
	}
	desc.items = items;
	if (!XTK_EL_STORE(el, desc)) return NULL;
	ui->composition.has_compounds = true;
	return el;
}

XtkEl *xtk_breadcrumb(XtkUi *ui, XtkBreadcrumbDesc desc) {
	XtkEl *el = xtk_el_new(ui, XTK_CTRL_BREADCRUMB, NULL);
	if (!el) return NULL;
	if (!dup_string_items(ui, &desc.items, &desc.nitem, desc.version)) return NULL;
	if (!XTK_EL_STORE(el, desc)) return NULL;
	return el;
}

static bool selector_dup_items(XtkUi *ui, XtkSelectorBarDesc *desc) {
	if (desc->nitem <= 0 || !desc->items) {
		desc->items = NULL;
		desc->nitem = 0;
		return true;
	}
	if (xtk_model_vervalid(desc->version)) return true;
	XtkSelectorItem *items
	  = ( XtkSelectorItem * ) xtk_arena_alloc(xtk_ui_arena(ui), sizeof(XtkSelectorItem) * ( size_t ) desc->nitem);
	if (!items) return false;
	for (int i = 0; i < desc->nitem; i++) {
		items [i]      = desc->items [i];
		items [i].text = xtk_strdup(ui, desc->items [i].text);
		items [i].icon = xtk_strdup(ui, desc->items [i].icon);
	}
	desc->items = items;
	return true;
}

XtkEl *xtk_selector(XtkUi *ui, XtkSelectorBarDesc desc) {
	XtkEl *el = xtk_el_new(ui, XTK_CTRL_SELECTOR, NULL);
	if (!el || !selector_dup_items(ui, &desc)) return NULL;
	if (!XTK_EL_STORE(el, desc)) return NULL;
	return el;
}

static bool segmented_dup_items(XtkUi *ui, XtkSegmentedDesc *desc) {
	if (desc->nitem <= 0 || !desc->items) {
		desc->items = NULL;
		desc->nitem = 0;
		return true;
	}
	if (xtk_model_vervalid(desc->version)) return true;
	XtkSegmentedItem *items
	  = ( XtkSegmentedItem * ) xtk_arena_alloc(xtk_ui_arena(ui), sizeof(*items) * ( size_t ) desc->nitem);
	if (!items) return false;
	for (int i = 0; i < desc->nitem; i++) {
		items [i]      = desc->items [i];
		items [i].text = xtk_strdup(ui, desc->items [i].text);
		items [i].icon = xtk_strdup(ui, desc->items [i].icon);
		items [i].tip  = xtk_strdup(ui, desc->items [i].tip);
	}
	desc->items = items;
	return true;
}

XtkEl *xtk_segmented(XtkUi *ui, XtkSegmentedDesc desc) {
	XtkEl *el = xtk_el_new(ui, XTK_CTRL_SEGMENTED, NULL);
	if (!el || !segmented_dup_items(ui, &desc)) return NULL;
	if (desc.nsel_range <= 0 || !desc.sel_ranges) {
		desc.sel_ranges = NULL;
		desc.nsel_range = 0;
	}
	else {
		size_t       size   = sizeof(XtkSelRange) * ( size_t ) desc.nsel_range;
		XtkSelRange *ranges = ( XtkSelRange * ) xtk_arena_alloc(xtk_ui_arena(ui), size);
		if (!ranges) return NULL;
		memcpy(ranges, desc.sel_ranges, size);
		desc.sel_ranges = ranges;
	}
	if (!XTK_EL_STORE(el, desc)) return NULL;
	return el;
}

XtkEl *xtk_rating(XtkUi *ui, XtkRatingDesc desc) {
	XtkEl *el = xtk_el_new(ui, XTK_CTRL_RATING, NULL);
	if (!el) return NULL;
	char const **texts [] = {
	  &desc.caption, &desc.glyph, &desc.unset_glyph, &desc.placeholder_glyph, &desc.hover_glyph,
	  &desc.hover_placeholder_glyph, &desc.disabled_glyph};
	for (size_t i = 0; i < sizeof(texts) / sizeof(texts [0]); i++) *texts [i] = xtk_strdup(ui, *texts [i]);
	if (!XTK_EL_STORE(el, desc)) return NULL;
	return el;
}

static XtkMenuDesc *menu_descs_dup(XtkUi *ui, XtkMenuBarDesc *desc) {
	XtkMenuDesc *menus = ( XtkMenuDesc * ) xtk_arena_alloc(
	  xtk_ui_arena(ui), sizeof(XtkMenuDesc) * ( size_t ) (desc->nmenu ? desc->nmenu : 1)
	);
	if (!menus) return NULL;
	for (int i = 0; i < desc->nmenu; i++) {
		menus [i]       = desc->menus [i];
		menus [i].title = xtk_strdup(ui, menus [i].title);
		if (menus [i].nitem < 0) menus [i].nitem = 0;
		menus [i].items = menu_items_dup(ui, menus [i].items, menus [i].nitem);
	}
	return menus;
}

static bool menubar_set_flyouts(XtkUi *ui, XtkEl *el, XtkMenuBarDesc const *desc) {
	XtkEl **flyouts
	  = ( XtkEl ** ) xtk_arena_alloc(xtk_ui_arena(ui), sizeof(*flyouts) * ( size_t ) (desc->nmenu ? desc->nmenu : 1));
	if (!flyouts) return false;
	for (int i = 0; i < desc->nmenu; i++) {
		flyouts [i] = menu_flyout_el(ui, desc->menus [i].title, desc->menus [i].items, desc->menus [i].nitem, NULL);
		if (!flyouts [i]) return false;
	}
	return xtk_el_setchildren(el, flyouts, desc->nmenu);
}

XtkEl *xtk_menubar(XtkUi *ui, XtkMenuBarDesc desc) {
	XtkEl *el = xtk_el_new(ui, XTK_CTRL_MENUBAR, NULL);
	if (!el) return NULL;
	if (desc.nmenu < 0) desc.nmenu = 0;
	desc.menus = menu_descs_dup(ui, &desc);
	if (!desc.menus || !XTK_EL_STORE(el, desc)) return NULL;
	if (!menubar_set_flyouts(ui, el, &desc)) return NULL;
	return el;
}

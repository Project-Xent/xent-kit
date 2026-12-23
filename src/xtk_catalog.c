#include <xtk/xtk_catalog.h>

#define COUNT_OF(a)           (( uint32_t ) (sizeof(a) / sizeof((a) [0])))
#define XTK_MIRROR_CANDIDATES 3u
#define GEOMETRY              (XTK_INVALIDATE_LAYOUT | XTK_INVALIDATE_PAINT | XTK_INVALIDATE_HIT_TEST)
#define CONTENT (XTK_INVALIDATE_LAYOUT | XTK_INVALIDATE_PAINT | XTK_INVALIDATE_SEMANTICS | XTK_INVALIDATE_ACCESS)
#define STATE   (XTK_INVALIDATE_PAINT | XTK_INVALIDATE_HIT_TEST | XTK_INVALIDATE_SEMANTICS | XTK_INVALIDATE_ACCESS)
#define TREE    (GEOMETRY | XTK_INVALIDATE_SEMANTICS | XTK_INVALIDATE_ACCESS)

static XtkPropDesc const properties [XTK_PROP_STANDARD_COUNT] = {
  [XTK_PROP_WIDTH]  = {XTK_PROP_WIDTH,                          "width",                               XTK_PROP_KIND_F32,      0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_HEIGHT] = {XTK_PROP_HEIGHT,                         "height",                              XTK_PROP_KIND_F32,      0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_GROW]   = {XTK_PROP_GROW,                           "grow",                                XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_LAYOUT,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SHRINK]
  = {XTK_PROP_SHRINK,                         "shrink",                              XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_LAYOUT,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_ALIGN_SELF]
  = {XTK_PROP_ALIGN_SELF,                     "align-self",                          XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_LAYOUT,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MARGIN_LEFT]
  = {XTK_PROP_MARGIN_LEFT,                    "margin-left",                         XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_LAYOUT,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MARGIN_TOP]
  = {XTK_PROP_MARGIN_TOP,                     "margin-top",                          XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_LAYOUT,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MARGIN_RIGHT]
  = {XTK_PROP_MARGIN_RIGHT,                   "margin-right",                        XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_LAYOUT,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MARGIN_BOTTOM]
  = {XTK_PROP_MARGIN_BOTTOM,                  "margin-bottom",                       XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_LAYOUT,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_TEXT] = {XTK_PROP_TEXT,                           "text",                                XTK_PROP_KIND_STRING,   0u, CONTENT,                                                                                         XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_TOOLTIP]
  = {XTK_PROP_TOOLTIP,                        "tooltip",                             XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_SEMANTICS | XTK_INVALIDATE_ACCESS,                                                XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_ENABLED] = {XTK_PROP_ENABLED,                        "enabled",                             XTK_PROP_KIND_BOOL,     0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_ICON]    = {XTK_PROP_ICON,                           "icon",                                XTK_PROP_KIND_STRING,   0u, CONTENT,                                                                                         XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_ORIENTATION]
  = {XTK_PROP_ORIENTATION,                    "orientation",                         XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_LAYOUT,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_ALIGN_ITEMS]
  = {XTK_PROP_ALIGN_ITEMS,                    "align-items",                         XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_LAYOUT,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_JUSTIFY_CONTENT]
  = {XTK_PROP_JUSTIFY_CONTENT,                "justify-content",                     XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_LAYOUT,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_GAP] = {XTK_PROP_GAP,                            "gap",                                 XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_LAYOUT,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_PADDING_LEFT]
  = {XTK_PROP_PADDING_LEFT,                   "padding-left",                        XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_LAYOUT,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_PADDING_TOP]
  = {XTK_PROP_PADDING_TOP,                    "padding-top",                         XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_LAYOUT,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_PADDING_RIGHT]
  = {XTK_PROP_PADDING_RIGHT,                  "padding-right",                       XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_LAYOUT,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_PADDING_BOTTOM]
  = {XTK_PROP_PADDING_BOTTOM,                 "padding-bottom",                      XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_LAYOUT,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_FILL] = {XTK_PROP_FILL,                           "fill",                                XTK_PROP_KIND_BOOL,     0u, XTK_INVALIDATE_LAYOUT,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_FIT_WIDTH]
  = {XTK_PROP_FIT_WIDTH,                      "fit-width",                           XTK_PROP_KIND_BOOL,     0u, XTK_INVALIDATE_LAYOUT,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_FIT_HEIGHT]
  = {XTK_PROP_FIT_HEIGHT,                     "fit-height",                          XTK_PROP_KIND_BOOL,     0u, XTK_INVALIDATE_LAYOUT,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_FONT_SIZE] = {XTK_PROP_FONT_SIZE,                      "font-size",                           XTK_PROP_KIND_F32,      0u, CONTENT,                                                                                         XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_FONT_WEIGHT]
  = {XTK_PROP_FONT_WEIGHT,                    "font-weight",                         XTK_PROP_KIND_ENUM,     0u, CONTENT,                                                                                         XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_TEXT_ALIGN]
  = {XTK_PROP_TEXT_ALIGN,                     "text-align",                          XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_LAYOUT | XTK_INVALIDATE_PAINT,                                                    XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_FOREGROUND]
  = {XTK_PROP_FOREGROUND,                     "foreground",                          XTK_PROP_KIND_COLOR,    0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_BUTTON_STYLE]
  = {XTK_PROP_BUTTON_STYLE,                   "button-style",                        XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_LAYOUT | XTK_INVALIDATE_PAINT,                                                    XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_CHECKED] = {XTK_PROP_CHECKED,                        "checked",                             XTK_PROP_KIND_BOOL,     0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MIN_F32]
  = {XTK_PROP_MIN_F32,                        "minimum-f32",                         XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_LAYOUT | XTK_INVALIDATE_PAINT,                                                    XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MAX_F32]
  = {XTK_PROP_MAX_F32,                        "maximum-f32",                         XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_LAYOUT | XTK_INVALIDATE_PAINT,                                                    XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_VALUE_F32]
  = {XTK_PROP_VALUE_F32,                      "value-f32",                           XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_PAINT | XTK_INVALIDATE_SEMANTICS,                                                 XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_STEP_F32]
  = {XTK_PROP_STEP_F32,                       "step-f32",                            XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_NONE,                                                                             XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_PLACEHOLDER]
  = {XTK_PROP_PLACEHOLDER,                    "placeholder",                         XTK_PROP_KIND_STRING,   0u, CONTENT,                                                                                         XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_IMAGE_SOURCE]
  = {XTK_PROP_IMAGE_SOURCE,                   "image-source",                        XTK_PROP_KIND_RESOURCE, 0u, CONTENT,                                                                                         XTK_RESOURCE_TYPE_IMAGE  },
  [XTK_PROP_IMAGE_STRETCH]
  = {XTK_PROP_IMAGE_STRETCH,                  "image-stretch",                       XTK_PROP_KIND_ENUM,     0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_INDETERMINATE]
  = {XTK_PROP_INDETERMINATE,                  "indeterminate",                       XTK_PROP_KIND_BOOL,     0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_VALUE_F64]
  = {XTK_PROP_VALUE_F64,                      "value-f64",                           XTK_PROP_KIND_F64,      0u, XTK_INVALIDATE_PAINT | XTK_INVALIDATE_SEMANTICS,                                                 XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MIN_F64]
  = {XTK_PROP_MIN_F64,                        "minimum-f64",                         XTK_PROP_KIND_F64,      0u, XTK_INVALIDATE_LAYOUT | XTK_INVALIDATE_PAINT,                                                    XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MAX_F64]
  = {XTK_PROP_MAX_F64,                        "maximum-f64",                         XTK_PROP_KIND_F64,      0u, XTK_INVALIDATE_LAYOUT | XTK_INVALIDATE_PAINT,                                                    XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_STEP_F64]
  = {XTK_PROP_STEP_F64,                       "step-f64",                            XTK_PROP_KIND_F64,      0u, XTK_INVALIDATE_NONE,                                                                             XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SELECTED_INDEX]
  = {XTK_PROP_SELECTED_INDEX,                 "selected-index",                      XTK_PROP_KIND_I32,      0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SELECTED] = {XTK_PROP_SELECTED,                       "selected",                            XTK_PROP_KIND_BOOL,     0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_ITEM_COUNT]
  = {XTK_PROP_ITEM_COUNT,                     "item-count",                          XTK_PROP_KIND_I32,      0u, XTK_INVALIDATE_LAYOUT,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_ITEMS] = {XTK_PROP_ITEMS,                          "items",                               XTK_PROP_KIND_BYTES,    0u, CONTENT,                                                                                         XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_ITEM_HEIGHT]
  = {XTK_PROP_ITEM_HEIGHT,                    "item-height",                         XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_LAYOUT,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_ITEM_WIDTH]
  = {XTK_PROP_ITEM_WIDTH,                     "item-width",                          XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_LAYOUT,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_COLUMN_COUNT]
  = {XTK_PROP_COLUMN_COUNT,                   "column-count",                        XTK_PROP_KIND_I32,      0u, XTK_INVALIDATE_LAYOUT,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SELECTION_MODE]
  = {XTK_PROP_SELECTION_MODE,                 "selection-mode",                      XTK_PROP_KIND_ENUM,     0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_ITEM_INVOKED_ENABLED]
  = {XTK_PROP_ITEM_INVOKED_ENABLED,           "item-invoked-enabled",                XTK_PROP_KIND_BOOL,     0u, XTK_INVALIDATE_NONE,                                                                             XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MAX_VISIBLE]
  = {XTK_PROP_MAX_VISIBLE,                    "max-visible",                         XTK_PROP_KIND_I32,      0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_NAV_VISIBILITY]
  = {XTK_PROP_NAV_VISIBILITY,                 "navigation-visibility",               XTK_PROP_KIND_ENUM,     0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_EXPANDED] = {XTK_PROP_EXPANDED,                       "expanded",                            XTK_PROP_KIND_BOOL,     0u, TREE,                                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_CONTENT_WIDTH]
  = {XTK_PROP_CONTENT_WIDTH,                  "content-width",                       XTK_PROP_KIND_F32,      0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_CONTENT_HEIGHT]
  = {XTK_PROP_CONTENT_HEIGHT,                 "content-height",                      XTK_PROP_KIND_F32,      0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_OPEN]    = {XTK_PROP_OPEN,                           "open",                                XTK_PROP_KIND_BOOL,     0u, TREE,                                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MESSAGE] = {XTK_PROP_MESSAGE,                        "message",                             XTK_PROP_KIND_STRING,   0u, CONTENT,                                                                                         XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SEVERITY]
  = {XTK_PROP_SEVERITY,                       "severity",                            XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_PAINT | XTK_INVALIDATE_SEMANTICS,                                                 XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_CLOSABLE]
  = {XTK_PROP_CLOSABLE,                       "closable",                            XTK_PROP_KIND_BOOL,     0u, STATE | XTK_INVALIDATE_LAYOUT,                                                                   XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_PULL_DIRECTION]
  = {XTK_PROP_PULL_DIRECTION,                 "pull-direction",                      XTK_PROP_KIND_ENUM,     0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_VISUALIZER_SIZE]
  = {XTK_PROP_VISUALIZER_SIZE,                "visualizer-size",                     XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_THRESHOLD_RATIO]
  = {XTK_PROP_THRESHOLD_RATIO,                "threshold-ratio",                     XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_REFRESHING] = {XTK_PROP_REFRESHING,                     "refreshing",                          XTK_PROP_KIND_BOOL,     0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_NAV_MODEL]  = {XTK_PROP_NAV_MODEL,                      "nav-model",                           XTK_PROP_KIND_BYTES,    0u, TREE,                                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_COMPONENT_PROPS]
  = {XTK_PROP_COMPONENT_PROPS,                "component-props",                     XTK_PROP_KIND_BYTES,    0u, TREE,                                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_TICK_FREQUENCY]
  = {XTK_PROP_TICK_FREQUENCY,                 "tick-frequency",                      XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_TICK_PLACEMENT]
  = {XTK_PROP_TICK_PLACEMENT,                 "tick-placement",                      XTK_PROP_KIND_ENUM,     0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SLIDER_SNAPS_TO]
  = {XTK_PROP_SLIDER_SNAPS_TO,                "slider-snaps-to",                     XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_NONE,                                                                             XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SMALL_CHANGE]
  = {XTK_PROP_SMALL_CHANGE,                   "small-change",                        XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_NONE,                                                                             XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_LARGE_CHANGE]
  = {XTK_PROP_LARGE_CHANGE,                   "large-change",                        XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_NONE,                                                                             XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_WRAP] = {XTK_PROP_WRAP,                           "wrap",                                XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_LAYOUT,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SUBTITLE] = {XTK_PROP_SUBTITLE,                       "subtitle",                            XTK_PROP_KIND_STRING,   0u, CONTENT,                                                                                         XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_PRIMARY_TEXT]
  = {XTK_PROP_PRIMARY_TEXT,                   "primary-text",                        XTK_PROP_KIND_STRING,   0u, CONTENT,                                                                                         XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SECONDARY_TEXT]
  = {XTK_PROP_SECONDARY_TEXT,                 "secondary-text",                      XTK_PROP_KIND_STRING,   0u, CONTENT,                                                                                         XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_CLOSE_TEXT]
  = {XTK_PROP_CLOSE_TEXT,                     "close-text",                          XTK_PROP_KIND_STRING,   0u, CONTENT,                                                                                         XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_ACTION_TEXT]
  = {XTK_PROP_ACTION_TEXT,                    "action-text",                         XTK_PROP_KIND_STRING,   0u, CONTENT,                                                                                         XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_PREFIX]   = {XTK_PROP_PREFIX,                         "prefix",                              XTK_PROP_KIND_STRING,   0u, CONTENT,                                                                                         XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SUFFIX]   = {XTK_PROP_SUFFIX,                         "suffix",                              XTK_PROP_KIND_STRING,   0u, CONTENT,                                                                                         XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_INITIALS] = {XTK_PROP_INITIALS,                       "initials",                            XTK_PROP_KIND_STRING,   0u, CONTENT,                                                                                         XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_BADGE_GLYPH]
  = {XTK_PROP_BADGE_GLYPH,                    "badge-glyph",                         XTK_PROP_KIND_STRING,   0u, CONTENT,                                                                                         XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_BADGE_MODE]
  = {XTK_PROP_BADGE_MODE,                     "badge-mode",                          XTK_PROP_KIND_ENUM,     0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_BADGE_VALUE]
  = {XTK_PROP_BADGE_VALUE,                    "badge-value",                         XTK_PROP_KIND_I32,      0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_DISPLAY_MODE]
  = {XTK_PROP_DISPLAY_MODE,                   "display-mode",                        XTK_PROP_KIND_ENUM,     0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_PLACEMENT] = {XTK_PROP_PLACEMENT,                      "placement",                           XTK_PROP_KIND_ENUM,     0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_TAIL_VISIBILITY]
  = {XTK_PROP_TAIL_VISIBILITY,                "tail-visibility",                     XTK_PROP_KIND_ENUM,     0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_FIRST_BUTTON]
  = {XTK_PROP_FIRST_BUTTON,                   "first-button",                        XTK_PROP_KIND_ENUM,     0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_PREVIOUS_BUTTON]
  = {XTK_PROP_PREVIOUS_BUTTON,                "previous-button",                     XTK_PROP_KIND_ENUM,     0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_NEXT_BUTTON]
  = {XTK_PROP_NEXT_BUTTON,                    "next-button",                         XTK_PROP_KIND_ENUM,     0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_LAST_BUTTON]
  = {XTK_PROP_LAST_BUTTON,                    "last-button",                         XTK_PROP_KIND_ENUM,     0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_PANE_PLACEMENT]
  = {XTK_PROP_PANE_PLACEMENT,                 "pane-placement",                      XTK_PROP_KIND_ENUM,     0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_ACTION_ACCENT]
  = {XTK_PROP_ACTION_ACCENT,                  "action-accent",                       XTK_PROP_KIND_BOOL,     0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_UNTARGETED]
  = {XTK_PROP_UNTARGETED,                     "untargeted",                          XTK_PROP_KIND_BOOL,     0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_LIGHT_DISMISS]
  = {XTK_PROP_LIGHT_DISMISS,                  "light-dismiss",                       XTK_PROP_KIND_BOOL,     0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_IS_GROUP]
  = {XTK_PROP_IS_GROUP,                       "is-group",                            XTK_PROP_KIND_BOOL,     0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_READ_ONLY] = {XTK_PROP_READ_ONLY,                      "read-only",                           XTK_PROP_KIND_BOOL,     0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_CLEAR_ENABLED]
  = {XTK_PROP_CLEAR_ENABLED,                  "clear-enabled",                       XTK_PROP_KIND_BOOL,     0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_BACK_DISABLED]
  = {XTK_PROP_BACK_DISABLED,                  "back-disabled",                       XTK_PROP_KIND_BOOL,     0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_INTEGRATE_WINDOW]
  = {XTK_PROP_INTEGRATE_WINDOW,               "integrate-window",                    XTK_PROP_KIND_BOOL,     0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SPIN_PLACEMENT]
  = {XTK_PROP_SPIN_PLACEMENT,                 "spin-button-placement",               XTK_PROP_KIND_ENUM,     0u, GEOMETRY | XTK_INVALIDATE_PAINT,                                                                 XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SHOW_BACK] = {XTK_PROP_SHOW_BACK,                      "show-back",                           XTK_PROP_KIND_BOOL,     0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SHOW_PANE_TOGGLE]
  = {XTK_PROP_SHOW_PANE_TOGGLE,               "show-pane-toggle",                    XTK_PROP_KIND_BOOL,     0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_OPEN_PANE_LENGTH]
  = {XTK_PROP_OPEN_PANE_LENGTH,               "open-pane-length",                    XTK_PROP_KIND_F32,      0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_COMPACT_PANE_LENGTH]
  = {XTK_PROP_COMPACT_PANE_LENGTH,            "compact-pane-length",                 XTK_PROP_KIND_F32,      0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_PLACEMENT_MARGIN]
  = {XTK_PROP_PLACEMENT_MARGIN,               "placement-margin",                    XTK_PROP_KIND_F32,      0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_PLACEHOLDER_F64]
  = {XTK_PROP_PLACEHOLDER_F64,                "placeholder-f64",                     XTK_PROP_KIND_F64,      0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_INITIAL_VALUE]
  = {XTK_PROP_INITIAL_VALUE,                  "initial-value",                       XTK_PROP_KIND_I32,      0u, XTK_INVALIDATE_NONE,                                                                             XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_URL] = {XTK_PROP_URL,                            "url",                                 XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_NONE,                                                                             XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_ADD_VISIBLE]
  = {XTK_PROP_ADD_VISIBLE,                    "add-visible",                         XTK_PROP_KIND_BOOL,     0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_VIEWPORT_SIZE]
  = {XTK_PROP_VIEWPORT_SIZE,                  "viewport-size",                       XTK_PROP_KIND_F64,      0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_INDICATOR_MODE]
  = {XTK_PROP_INDICATOR_MODE,                 "indicator-mode",                      XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SHOULD_LOOP]
  = {XTK_PROP_SHOULD_LOOP,                    "should-loop",                         XTK_PROP_KIND_BOOL,     0u, XTK_INVALIDATE_LAYOUT,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_IS_THREE_STATE]
  = {XTK_PROP_IS_THREE_STATE,                 "is-three-state",                      XTK_PROP_KIND_BOOL,     0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_PROGRESS_STATE]
  = {XTK_PROP_PROGRESS_STATE,                 "progress-state",                      XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_PAINT | XTK_INVALIDATE_SEMANTICS,                                                 XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_IS_RANGE]
  = {XTK_PROP_IS_RANGE,                       "is-range",                            XTK_PROP_KIND_BOOL,     0u, XTK_INVALIDATE_LAYOUT | XTK_INVALIDATE_PAINT,                                                    XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_RANGE_START]
  = {XTK_PROP_RANGE_START,                    "range-start",                         XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_PAINT | XTK_INVALIDATE_SEMANTICS,                                                 XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_RANGE_END]
  = {XTK_PROP_RANGE_END,                      "range-end",                           XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_PAINT | XTK_INVALIDATE_SEMANTICS,                                                 XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_IS_EDITABLE]
  = {XTK_PROP_IS_EDITABLE,                    "is-editable",                         XTK_PROP_KIND_BOOL,     0u, XTK_INVALIDATE_LAYOUT | XTK_INVALIDATE_PAINT,                                                    XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_HEADER] = {XTK_PROP_HEADER,                         "header",                              XTK_PROP_KIND_STRING,   0u, CONTENT,                                                                                         XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_DATE]   = {XTK_PROP_DATE,                           "date",                                XTK_PROP_KIND_I32,      0u, CONTENT,                                                                                         XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_TIME]   = {XTK_PROP_TIME,                           "time",                                XTK_PROP_KIND_I32,      0u, CONTENT,                                                                                         XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MIN_YEAR]
  = {XTK_PROP_MIN_YEAR,                       "minimum-year",                        XTK_PROP_KIND_I32,      0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MAX_YEAR]
  = {XTK_PROP_MAX_YEAR,                       "maximum-year",                        XTK_PROP_KIND_I32,      0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MIN_DATE]
  = {XTK_PROP_MIN_DATE,                       "minimum-date",                        XTK_PROP_KIND_I32,      0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MAX_DATE]
  = {XTK_PROP_MAX_DATE,                       "maximum-date",                        XTK_PROP_KIND_I32,      0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_FIRST_DAY]
  = {XTK_PROP_FIRST_DAY,                      "first-day-of-week",                   XTK_PROP_KIND_I32,      0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_CLOCK] = {XTK_PROP_CLOCK,                          "clock",                               XTK_PROP_KIND_ENUM,     0u, CONTENT,                                                                                         XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MINUTE_INCREMENT]
  = {XTK_PROP_MINUTE_INCREMENT,               "minute-increment",                    XTK_PROP_KIND_I32,      0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_COLOR]
  = {XTK_PROP_COLOR,                          "color",                               XTK_PROP_KIND_COLOR,    0u, XTK_INVALIDATE_PAINT | XTK_INVALIDATE_SEMANTICS,                                                 XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_ALPHA_ENABLED]
  = {XTK_PROP_ALPHA_ENABLED,                  "alpha-enabled",                       XTK_PROP_KIND_BOOL,     0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MORE_BUTTON_VISIBLE]
  = {XTK_PROP_MORE_BUTTON_VISIBLE,            "more-button-visible",                 XTK_PROP_KIND_BOOL,     0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SPECTRUM]
  = {XTK_PROP_SPECTRUM,                       "spectrum-components",                 XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_PROGRESS_ACTIVE]
  = {XTK_PROP_PROGRESS_ACTIVE,                "is-active",                           XTK_PROP_KIND_BOOL,     0u, XTK_INVALIDATE_PAINT | XTK_INVALIDATE_SEMANTICS,                                                 XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_PROGRESS_BORDER_WIDTH]
  = {XTK_PROP_PROGRESS_BORDER_WIDTH,          "progress-border-width",               XTK_PROP_KIND_F32,      0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MULTILINE] = {XTK_PROP_MULTILINE,                      "multiline",                           XTK_PROP_KIND_BOOL,     0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MAX_LINES] = {XTK_PROP_MAX_LINES,                      "max-lines",                           XTK_PROP_KIND_I32,      0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_TEXT_TRIM]
  = {XTK_PROP_TEXT_TRIM,                      "text-trimming",                       XTK_PROP_KIND_ENUM,     0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_TEXT_WRAP]
  = {XTK_PROP_TEXT_WRAP,                      "text-wrapping",                       XTK_PROP_KIND_BOOL,     0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SELECTABLE]
  = {XTK_PROP_SELECTABLE,                     "is-text-selection-enabled",           XTK_PROP_KIND_BOOL,     0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_REALIZED_FIRST]
  = {XTK_PROP_REALIZED_FIRST,                 "realized-first",                      XTK_PROP_KIND_I32,      0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SCROLL_X]
  = {XTK_PROP_SCROLL_X,                       "horizontal-offset",                   XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_PAINT | XTK_INVALIDATE_HIT_TEST,                                                  XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SCROLL_Y]
  = {XTK_PROP_SCROLL_Y,                       "vertical-offset",                     XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_PAINT | XTK_INVALIDATE_HIT_TEST,                                                  XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MIN_WIDTH] = {XTK_PROP_MIN_WIDTH,                      "min-width",                           XTK_PROP_KIND_F32,      0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MAX_WIDTH] = {XTK_PROP_MAX_WIDTH,                      "max-width",                           XTK_PROP_KIND_F32,      0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_RESIZABLE]
  = {XTK_PROP_RESIZABLE,                      "is-resizable",                        XTK_PROP_KIND_BOOL,     0u, XTK_INVALIDATE_HIT_TEST,                                                                         XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SORT_DIRECTION]
  = {XTK_PROP_SORT_DIRECTION,                 "sort-direction",                      XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_PAINT | XTK_INVALIDATE_SEMANTICS,                                                 XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_IS_STICKY] = {XTK_PROP_IS_STICKY,                      "is-sticky",                           XTK_PROP_KIND_BOOL,     0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_CLOSED_DISPLAY_MODE]
  = {XTK_PROP_CLOSED_DISPLAY_MODE,            "closed-display-mode",                 XTK_PROP_KIND_ENUM,     0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_DEFAULT_LABEL_POSITION]
  = {XTK_PROP_DEFAULT_LABEL_POSITION,         "default-label-position",              XTK_PROP_KIND_ENUM,     0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_OVERFLOW_BUTTON_VISIBILITY]
  = {XTK_PROP_OVERFLOW_BUTTON_VISIBILITY,     "overflow-button-visibility",          XTK_PROP_KIND_ENUM,     0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_DYNAMIC_OVERFLOW]
  = {XTK_PROP_DYNAMIC_OVERFLOW,               "is-dynamic-overflow-enabled",         XTK_PROP_KIND_BOOL,     0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_FLAT] = {XTK_PROP_FLAT,                           "flat",                                XTK_PROP_KIND_BOOL,     0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SECONDARY]
  = {XTK_PROP_SECONDARY,                      "is-secondary",                        XTK_PROP_KIND_BOOL,     0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_DYNAMIC_OVERFLOW_ORDER]
  = {XTK_PROP_DYNAMIC_OVERFLOW_ORDER,         "dynamic-overflow-order",              XTK_PROP_KIND_I32,      0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_LABEL_POSITION]
  = {XTK_PROP_LABEL_POSITION,                 "label-position",                      XTK_PROP_KIND_ENUM,     0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_ACCELERATOR_TEXT]
  = {XTK_PROP_ACCELERATOR_TEXT,               "keyboard-accelerator-text",           XTK_PROP_KIND_STRING,   0u, GEOMETRY | XTK_INVALIDATE_PAINT,                                                                 XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_DROP_OPERATION]
  = {XTK_PROP_DROP_OPERATION,                 "accepted-operation",                  XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_HIT_TEST,                                                                         XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_DRAG_TEXT]
  = {XTK_PROP_DRAG_TEXT,                      "drag-text",                           XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_HIT_TEST,                                                                         XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_DRAG_FILES]
  = {XTK_PROP_DRAG_FILES,                     "drag-files",                          XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_HIT_TEST,                                                                         XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_GROUPS]
  = {XTK_PROP_GROUPS,                         "groups",                              XTK_PROP_KIND_BYTES,    0u, XTK_INVALIDATE_LAYOUT,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_RECTANGLE_SELECTION]
  = {XTK_PROP_RECTANGLE_SELECTION,            "rectangle-selection",                 XTK_PROP_KIND_BOOL,     0u, XTK_INVALIDATE_HIT_TEST,                                                                         XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_NINE_GRID_LEFT]
  = {XTK_PROP_NINE_GRID_LEFT,                 "nine-grid-left",                      XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_NINE_GRID_TOP]
  = {XTK_PROP_NINE_GRID_TOP,                  "nine-grid-top",                       XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_NINE_GRID_RIGHT]
  = {XTK_PROP_NINE_GRID_RIGHT,                "nine-grid-right",                     XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_NINE_GRID_BOTTOM]
  = {XTK_PROP_NINE_GRID_BOTTOM,               "nine-grid-bottom",                    XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_FLOW_DIRECTION]
  = {XTK_PROP_FLOW_DIRECTION,                 "flow-direction",                      XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_LAYOUT | XTK_INVALIDATE_PAINT | XTK_INVALIDATE_HIT_TEST,                          XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_A11Y_NAME]
  = {XTK_PROP_A11Y_NAME,                      "automation-name",                     XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_ACCESS,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_A11Y_ID]
  = {XTK_PROP_A11Y_ID,                        "automation-id",                       XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_ACCESS,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_A11Y_HELP]
  = {XTK_PROP_A11Y_HELP,                      "help-text",                           XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_ACCESS,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_A11Y_DESCRIPTION]
  = {XTK_PROP_A11Y_DESCRIPTION,               "full-description",                    XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_ACCESS,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_A11Y_ITEM_STATUS]
  = {XTK_PROP_A11Y_ITEM_STATUS,               "item-status",                         XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_ACCESS,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_A11Y_ITEM_TYPE]
  = {XTK_PROP_A11Y_ITEM_TYPE,                 "item-type",                           XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_ACCESS,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_A11Y_CONTROL_TYPE]
  = {XTK_PROP_A11Y_CONTROL_TYPE,              "localized-control-type",              XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_ACCESS,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_A11Y_ACCELERATOR]
  = {XTK_PROP_A11Y_ACCELERATOR,               "accelerator-key",                     XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_ACCESS,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_A11Y_ACCESS_KEY]
  = {XTK_PROP_A11Y_ACCESS_KEY,                "access-key",                          XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_ACCESS,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_A11Y_LANDMARK]
  = {XTK_PROP_A11Y_LANDMARK,                  "landmark-type",                       XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_ACCESS,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_A11Y_LANDMARK_NAME]
  = {XTK_PROP_A11Y_LANDMARK_NAME,             "localized-landmark-type",             XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_ACCESS,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_A11Y_LIVE]
  = {XTK_PROP_A11Y_LIVE,                      "live-setting",                        XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_ACCESS,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_A11Y_HEADING]
  = {XTK_PROP_A11Y_HEADING,                   "heading-level",                       XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_ACCESS,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_A11Y_VIEW]
  = {XTK_PROP_A11Y_VIEW,                      "accessibility-view",                  XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_ACCESS,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_A11Y_REQUIRED]
  = {XTK_PROP_A11Y_REQUIRED,                  "is-required-for-form",                XTK_PROP_KIND_BOOL,     0u, XTK_INVALIDATE_ACCESS,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_A11Y_DATA_VALID]
  = {XTK_PROP_A11Y_DATA_VALID,                "is-data-valid-for-form",              XTK_PROP_KIND_BOOL,     0u, XTK_INVALIDATE_ACCESS,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_A11Y_PERIPHERAL]
  = {XTK_PROP_A11Y_PERIPHERAL,                "is-peripheral",                       XTK_PROP_KIND_BOOL,     0u, XTK_INVALIDATE_ACCESS,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_A11Y_DIALOG]
  = {XTK_PROP_A11Y_DIALOG,                    "is-dialog",                           XTK_PROP_KIND_BOOL,     0u, XTK_INVALIDATE_ACCESS,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_A11Y_POSITION]
  = {XTK_PROP_A11Y_POSITION,                  "position-in-set",                     XTK_PROP_KIND_I32,      0u, XTK_INVALIDATE_ACCESS,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_A11Y_SIZE]
  = {XTK_PROP_A11Y_SIZE,                      "size-of-set",                         XTK_PROP_KIND_I32,      0u, XTK_INVALIDATE_ACCESS,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_A11Y_LEVEL]
  = {XTK_PROP_A11Y_LEVEL,                     "level",                               XTK_PROP_KIND_I32,      0u, XTK_INVALIDATE_ACCESS,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_A11Y_CULTURE]
  = {XTK_PROP_A11Y_CULTURE,                   "culture",                             XTK_PROP_KIND_I32,      0u, XTK_INVALIDATE_ACCESS,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_A11Y_LABELED_BY]
  = {XTK_PROP_A11Y_LABELED_BY,                "labeled-by",                          XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_ACCESS,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_A11Y_DESCRIBED_BY]
  = {XTK_PROP_A11Y_DESCRIBED_BY,              "described-by",                        XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_ACCESS,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_A11Y_FLOWS_TO]
  = {XTK_PROP_A11Y_FLOWS_TO,                  "flows-to",                            XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_ACCESS,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_A11Y_FLOWS_FROM]
  = {XTK_PROP_A11Y_FLOWS_FROM,                "flows-from",                          XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_ACCESS,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_A11Y_CONTROLLED]
  = {XTK_PROP_A11Y_CONTROLLED,                "controlled-peers",                    XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_ACCESS,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_HIDE_ENDS] = {XTK_PROP_HIDE_ENDS,                      "hide-ends",                           XTK_PROP_KIND_BOOL,     0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_DIALOG_DEFAULT_BUTTON]
  = {XTK_PROP_DIALOG_DEFAULT_BUTTON,          "dialog-default-button",               XTK_PROP_KIND_ENUM,     0u, STATE | XTK_INVALIDATE_PAINT,                                                                    XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_BADGE_IMAGE_SOURCE]
  = {XTK_PROP_BADGE_IMAGE_SOURCE,             "badge-image-source",                  XTK_PROP_KIND_RESOURCE, 0u, XTK_INVALIDATE_PAINT | XTK_INVALIDATE_SEMANTICS,                                                 XTK_RESOURCE_TYPE_IMAGE  },
  [XTK_PROP_BADGE_TEXT]
  = {XTK_PROP_BADGE_TEXT,                     "badge-text",                          XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_SEMANTICS,                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SETTINGS_VISIBLE]
  = {XTK_PROP_SETTINGS_VISIBLE,               "settings-visible",                    XTK_PROP_KIND_BOOL,     0u, XTK_INVALIDATE_LAYOUT | XTK_INVALIDATE_SEMANTICS,                                                XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_PANE_TITLE]
  = {XTK_PROP_PANE_TITLE,                     "pane-title",                          XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_LAYOUT | XTK_INVALIDATE_PAINT,                                                    XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_NAV_SLOT] = {XTK_PROP_NAV_SLOT,                       "nav-slot",                            XTK_PROP_KIND_ENUM,     0u, TREE,                                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_ALWAYS_SHOW_HEADER]
  = {XTK_PROP_ALWAYS_SHOW_HEADER,             "always-show-header",                  XTK_PROP_KIND_BOOL,     0u, XTK_INVALIDATE_LAYOUT,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_NAV_BACK_BUTTON]
  = {XTK_PROP_NAV_BACK_BUTTON,                "nav-back-button",                     XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_LAYOUT | XTK_INVALIDATE_SEMANTICS,                                                XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_NAV_BACK_ENABLED]
  = {XTK_PROP_NAV_BACK_ENABLED,               "nav-back-enabled",                    XTK_PROP_KIND_BOOL,     0u, STATE | XTK_INVALIDATE_SEMANTICS,                                                                XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_STYLE_BG]
  = {XTK_PROP_STYLE_BG,                       "style-background",                    XTK_PROP_KIND_COLOR,    0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_STYLE_BORDER]
  = {XTK_PROP_STYLE_BORDER,                   "style-border-color",                  XTK_PROP_KIND_COLOR,    0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_STYLE_RADIUS]
  = {XTK_PROP_STYLE_RADIUS,                   "style-corner-radius",                 XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_STYLE_BORDER_W]
  = {XTK_PROP_STYLE_BORDER_W,                 "style-border-width",                  XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_STYLE_OPACITY]
  = {XTK_PROP_STYLE_OPACITY,                  "style-opacity",                       XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_STYLE_TX]
  = {XTK_PROP_STYLE_TX,                       "style-translate-x",                   XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_STYLE_TY]
  = {XTK_PROP_STYLE_TY,                       "style-translate-y",                   XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_STYLE_SX]
  = {XTK_PROP_STYLE_SX,                       "style-scale-x",                       XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_STYLE_SY]
  = {XTK_PROP_STYLE_SY,                       "style-scale-y",                       XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_STYLE_ROTATION]
  = {XTK_PROP_STYLE_ROTATION,                 "style-rotation",                      XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MOTION_IMPLICIT]
  = {XTK_PROP_MOTION_IMPLICIT,                "motion-implicit",                     XTK_PROP_KIND_BYTES,    0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MOTION_ENTER_EXIT]
  = {XTK_PROP_MOTION_ENTER_EXIT,              "motion-enter-exit",                   XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_CONNECTED_KEY]
  = {XTK_PROP_CONNECTED_KEY,                  "connected-key",                       XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_CONNECTED_CONFIG]
  = {XTK_PROP_CONNECTED_CONFIG,               "connected-config",                    XTK_PROP_KIND_BYTES,    0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_CONNECTED_COORD]
  = {XTK_PROP_CONNECTED_COORD,                "connected-coord",                     XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_FRAME_TRANSITION]
  = {XTK_PROP_FRAME_TRANSITION,               "frame-transition",                    XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_FRAME_BACK] = {XTK_PROP_FRAME_BACK,                     "frame-back",                          XTK_PROP_KIND_BOOL,     0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_FRAME_PAGE_KEY]
  = {XTK_PROP_FRAME_PAGE_KEY,                 "frame-page-key",                      XTK_PROP_KIND_I32,      0u, TREE,                                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_FONT_FAMILY]
  = {XTK_PROP_FONT_FAMILY,                    "font-family",                         XTK_PROP_KIND_STRING,   0u, CONTENT,                                                                                         XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MIRROR_RTL]
  = {XTK_PROP_MIRROR_RTL,                     "mirrored-when-rtl",                   XTK_PROP_KIND_BOOL,     0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_LANG]
  = {XTK_PROP_LANG,                           "language",                            XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_LAYOUT | XTK_INVALIDATE_PAINT | XTK_INVALIDATE_SEMANTICS | XTK_INVALIDATE_ACCESS, XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_TAB_STOP]
  = {XTK_PROP_TAB_STOP,                       "is-tab-stop",                         XTK_PROP_KIND_BOOL,     0u, STATE | XTK_INVALIDATE_ACCESS,                                                                   XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_TAB_INDEX]
  = {XTK_PROP_TAB_INDEX,                      "tab-index",                           XTK_PROP_KIND_I32,      0u, STATE | XTK_INVALIDATE_ACCESS,                                                                   XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_TAB_NAV]
  = {XTK_PROP_TAB_NAV,                        "tab-focus-navigation",                XTK_PROP_KIND_ENUM,     0u, STATE | XTK_INVALIDATE_ACCESS,                                                                   XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SELECTED_RANGES]
  = {XTK_PROP_SELECTED_RANGES,                "selected-ranges",                     XTK_PROP_KIND_BYTES,    0u, STATE | XTK_INVALIDATE_SEMANTICS,                                                                XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_CANVAS_DL]
  = {XTK_PROP_CANVAS_DL,                      "canvas-dl",                           XTK_PROP_KIND_BYTES,    0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SHAPE_FILL]
  = {XTK_PROP_SHAPE_FILL,                     "shape-fill",                          XTK_PROP_KIND_COLOR,    0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SHAPE_FILL_GRAD]
  = {XTK_PROP_SHAPE_FILL_GRAD,                "shape-fill-gradient",                 XTK_PROP_KIND_BYTES,    0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SHAPE_STROKE]
  = {XTK_PROP_SHAPE_STROKE,                   "shape-stroke",                        XTK_PROP_KIND_COLOR,    0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SHAPE_STROKE_GRAD]
  = {XTK_PROP_SHAPE_STROKE_GRAD,              "shape-stroke-gradient",               XTK_PROP_KIND_BYTES,    0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_STROKE_WIDTH]
  = {XTK_PROP_STROKE_WIDTH,                   "stroke-width",                        XTK_PROP_KIND_F32,      0u, GEOMETRY | XTK_INVALIDATE_PAINT,                                                                 XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_STROKE_MITER_LIMIT]
  = {XTK_PROP_STROKE_MITER_LIMIT,             "stroke-miter-limit",                  XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_STROKE_START_CAP]
  = {XTK_PROP_STROKE_START_CAP,               "stroke-start-cap",                    XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_STROKE_END_CAP]
  = {XTK_PROP_STROKE_END_CAP,                 "stroke-end-cap",                      XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_STROKE_DASH_CAP]
  = {XTK_PROP_STROKE_DASH_CAP,                "stroke-dash-cap",                     XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_STROKE_JOIN]
  = {XTK_PROP_STROKE_JOIN,                    "stroke-join",                         XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_STROKE_DASH_OFFSET]
  = {XTK_PROP_STROKE_DASH_OFFSET,             "stroke-dash-offset",                  XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_STROKE_DASH_ARRAY]
  = {XTK_PROP_STROKE_DASH_ARRAY,              "stroke-dash-array",                   XTK_PROP_KIND_BYTES,    0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SHAPE_STRETCH]
  = {XTK_PROP_SHAPE_STRETCH,                  "shape-stretch",                       XTK_PROP_KIND_ENUM,     0u, GEOMETRY | XTK_INVALIDATE_PAINT,                                                                 XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_RADIUS_X]
  = {XTK_PROP_RADIUS_X,                       "radius-x",                            XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_RADIUS_Y]
  = {XTK_PROP_RADIUS_Y,                       "radius-y",                            XTK_PROP_KIND_F32,      0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_LINE_X1]
  = {XTK_PROP_LINE_X1,                        "line-x1",                             XTK_PROP_KIND_F32,      0u, GEOMETRY | XTK_INVALIDATE_PAINT,                                                                 XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_LINE_Y1]
  = {XTK_PROP_LINE_Y1,                        "line-y1",                             XTK_PROP_KIND_F32,      0u, GEOMETRY | XTK_INVALIDATE_PAINT,                                                                 XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_LINE_X2]
  = {XTK_PROP_LINE_X2,                        "line-x2",                             XTK_PROP_KIND_F32,      0u, GEOMETRY | XTK_INVALIDATE_PAINT,                                                                 XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_LINE_Y2]
  = {XTK_PROP_LINE_Y2,                        "line-y2",                             XTK_PROP_KIND_F32,      0u, GEOMETRY | XTK_INVALIDATE_PAINT,                                                                 XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SHAPE_POINTS]
  = {XTK_PROP_SHAPE_POINTS,                   "shape-points",                        XTK_PROP_KIND_BYTES,    0u, GEOMETRY | XTK_INVALIDATE_PAINT,                                                                 XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_FILL_RULE]
  = {XTK_PROP_FILL_RULE,                      "fill-rule",                           XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_PATH_DATA]
  = {XTK_PROP_PATH_DATA,                      "path-data",                           XTK_PROP_KIND_STRING,   0u, GEOMETRY | XTK_INVALIDATE_PAINT,                                                                 XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_DESCRIPTION]
  = {XTK_PROP_DESCRIPTION,                    "description",                         XTK_PROP_KIND_STRING,   0u, CONTENT | GEOMETRY,                                                                              XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MAX_LENGTH] = {XTK_PROP_MAX_LENGTH,                     "max-length",                          XTK_PROP_KIND_I32,      0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_CHARACTER_CASING]
  = {XTK_PROP_CHARACTER_CASING,               "character-casing",                    XTK_PROP_KIND_ENUM,     0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_PASSWORD_CHAR]
  = {XTK_PROP_PASSWORD_CHAR,                  "password-char",                       XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_REVEAL_MODE]
  = {XTK_PROP_REVEAL_MODE,                    "password-reveal-mode",                XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_PAINT | STATE,                                                                    XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_LARGE_STEP_F64]
  = {XTK_PROP_LARGE_STEP_F64,                 "large-step-f64",                      XTK_PROP_KIND_F64,      0u, XTK_INVALIDATE_NONE,                                                                             XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_VALIDATION_MODE]
  = {XTK_PROP_VALIDATION_MODE,                "validation-mode",                     XTK_PROP_KIND_ENUM,     0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_WRAP_ENABLED]
  = {XTK_PROP_WRAP_ENABLED,                   "is-wrap-enabled",                     XTK_PROP_KIND_BOOL,     0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_ACCEPTS_EXPRESSION]
  = {XTK_PROP_ACCEPTS_EXPRESSION,             "accepts-expression",                  XTK_PROP_KIND_BOOL,     0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SELECTION_START]
  = {XTK_PROP_SELECTION_START,                "selection-start",                     XTK_PROP_KIND_I32,      0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SELECTION_LENGTH]
  = {XTK_PROP_SELECTION_LENGTH,               "selection-length",                    XTK_PROP_KIND_I32,      0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_FONT_STYLE]
  = {XTK_PROP_FONT_STYLE,                     "font-style",                          XTK_PROP_KIND_ENUM,     0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_TEXT_DECORATIONS]
  = {XTK_PROP_TEXT_DECORATIONS,               "text-decorations",                    XTK_PROP_KIND_I32,      0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MAX_DROPDOWN_HEIGHT]
  = {XTK_PROP_MAX_DROPDOWN_HEIGHT,            "max-drop-down-height",                XTK_PROP_KIND_F32,      0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_TEXT_SEARCH]
  = {XTK_PROP_TEXT_SEARCH,                    "is-text-search-enabled",              XTK_PROP_KIND_BOOL,     0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MAX_SUGGESTION_HEIGHT]
  = {XTK_PROP_MAX_SUGGESTION_HEIGHT,          "max-suggestion-list-height",          XTK_PROP_KIND_F32,      0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_UPDATE_TEXT_ON_SELECT]
  = {XTK_PROP_UPDATE_TEXT_ON_SELECT,          "update-text-on-select",               XTK_PROP_KIND_BOOL,     0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_CLICK_MODE] = {XTK_PROP_CLICK_MODE,                     "click-mode",                          XTK_PROP_KIND_ENUM,     0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_REPEAT_DELAY]
  = {XTK_PROP_REPEAT_DELAY,                   "repeat-delay",                        XTK_PROP_KIND_I32,      0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_REPEAT_INTERVAL]
  = {XTK_PROP_REPEAT_INTERVAL,                "repeat-interval",                     XTK_PROP_KIND_I32,      0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_GROUP_NAME]
  = {XTK_PROP_GROUP_NAME,                     "group-name",                          XTK_PROP_KIND_STRING,   0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_ON_CONTENT]
  = {XTK_PROP_ON_CONTENT,                     "on-content",                          XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_LAYOUT | XTK_INVALIDATE_PAINT | CONTENT,                                          XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_OFF_CONTENT]
  = {XTK_PROP_OFF_CONTENT,                    "off-content",                         XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_LAYOUT | XTK_INVALIDATE_PAINT | CONTENT,                                          XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_DIRECTION_REVERSED]
  = {XTK_PROP_DIRECTION_REVERSED,             "is-direction-reversed",               XTK_PROP_KIND_BOOL,     0u, XTK_INVALIDATE_LAYOUT | XTK_INVALIDATE_PAINT,                                                    XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_THUMB_TOOLTIP]
  = {XTK_PROP_THUMB_TOOLTIP,                  "is-thumb-tool-tip-enabled",           XTK_PROP_KIND_BOOL,     0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_VERTICAL_TIP_PLACEMENT]
  = {XTK_PROP_VERTICAL_TIP_PLACEMENT,         "vertical-tool-tip-placement",         XTK_PROP_KIND_ENUM,     0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_RATING_GLYPH]
  = {XTK_PROP_RATING_GLYPH,                   "rating-glyph",                        XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_RATING_UNSET_GLYPH]
  = {XTK_PROP_RATING_UNSET_GLYPH,             "rating-unset-glyph",                  XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_RATING_IMAGE]
  = {XTK_PROP_RATING_IMAGE,                   "rating-image",                        XTK_PROP_KIND_RESOURCE, 0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_RATING_UNSET_IMAGE]
  = {XTK_PROP_RATING_UNSET_IMAGE,             "rating-unset-image",                  XTK_PROP_KIND_RESOURCE, 0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_RATING_PLACEHOLDER_GLYPH]
  = {XTK_PROP_RATING_PLACEHOLDER_GLYPH,       "rating-placeholder-glyph",            XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_RATING_PLACEHOLDER_IMAGE]
  = {XTK_PROP_RATING_PLACEHOLDER_IMAGE,       "rating-placeholder-image",            XTK_PROP_KIND_RESOURCE, 0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_RATING_HOVER_GLYPH]
  = {XTK_PROP_RATING_HOVER_GLYPH,             "rating-hover-glyph",                  XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_RATING_HOVER_IMAGE]
  = {XTK_PROP_RATING_HOVER_IMAGE,             "rating-hover-image",                  XTK_PROP_KIND_RESOURCE, 0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_RATING_HOVER_PLACEHOLDER_GLYPH]
  = {XTK_PROP_RATING_HOVER_PLACEHOLDER_GLYPH, "rating-hover-placeholder-glyph",      XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_RATING_HOVER_PLACEHOLDER_IMAGE]
  = {XTK_PROP_RATING_HOVER_PLACEHOLDER_IMAGE, "rating-hover-placeholder-image",      XTK_PROP_KIND_RESOURCE, 0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_RATING_DISABLED_GLYPH]
  = {XTK_PROP_RATING_DISABLED_GLYPH,          "rating-disabled-glyph",               XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_RATING_DISABLED_IMAGE]
  = {XTK_PROP_RATING_DISABLED_IMAGE,          "rating-disabled-image",               XTK_PROP_KIND_RESOURCE, 0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_DEFER_CLOSE]
  = {XTK_PROP_DEFER_CLOSE,                    "defer-close",                         XTK_PROP_KIND_BOOL,     0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_H_SCROLLBAR_VIS]
  = {XTK_PROP_H_SCROLLBAR_VIS,                "horizontal-scroll-bar-visibility",    XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_PAINT | XTK_INVALIDATE_HIT_TEST,                                                  XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_V_SCROLLBAR_VIS] = {XTK_PROP_V_SCROLLBAR_VIS,                "vertical-scroll-bar-visibility",      XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_PAINT | XTK_INVALIDATE_HIT_TEST,                                                  XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_H_SCROLL_MODE]
  = {XTK_PROP_H_SCROLL_MODE,                  "horizontal-scroll-mode",              XTK_PROP_KIND_ENUM,     0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_V_SCROLL_MODE]
  = {XTK_PROP_V_SCROLL_MODE,                  "vertical-scroll-mode",                XTK_PROP_KIND_ENUM,     0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_H_ANCHOR_RATIO]
  = {XTK_PROP_H_ANCHOR_RATIO,                 "horizontal-anchor-ratio",             XTK_PROP_KIND_F32,      0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_V_ANCHOR_RATIO]
  = {XTK_PROP_V_ANCHOR_RATIO,                 "vertical-anchor-ratio",               XTK_PROP_KIND_F32,      0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MULTI_CHECKBOX]
  = {XTK_PROP_MULTI_CHECKBOX,                 "is-multi-select-check-box-enabled",   XTK_PROP_KIND_BOOL,     0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SELECTION_FOLLOWS_FOCUS]
  = {XTK_PROP_SELECTION_FOLLOWS_FOCUS,        "single-selection-follows-focus",      XTK_PROP_KIND_BOOL,     0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_CACHE_LENGTH]
  = {XTK_PROP_CACHE_LENGTH,                   "cache-length",                        XTK_PROP_KIND_F32,      0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_EXPANDED_GLYPH]
  = {XTK_PROP_EXPANDED_GLYPH,                 "expanded-glyph",                      XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_COLLAPSED_GLYPH]
  = {XTK_PROP_COLLAPSED_GLYPH,                "collapsed-glyph",                     XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_TAB_WIDTH_MODE]
  = {XTK_PROP_TAB_WIDTH_MODE,                 "tab-width-mode",                      XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_LAYOUT,                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_CLOSE_OVERLAY_MODE]
  = {XTK_PROP_CLOSE_OVERLAY_MODE,             "close-button-overlay-mode",           XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_LAYOUT | XTK_INVALIDATE_PAINT,                                                    XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_TAB_NOT_CLOSABLE]
  = {XTK_PROP_TAB_NOT_CLOSABLE,               "tab-not-closable",                    XTK_PROP_KIND_BYTES,    0u, XTK_INVALIDATE_LAYOUT | XTK_INVALIDATE_PAINT,                                                    XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_CAN_REORDER]
  = {XTK_PROP_CAN_REORDER,                    "can-reorder",                         XTK_PROP_KIND_BOOL,     0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_WRAP_MODE]
  = {XTK_PROP_WRAP_MODE,                      "wrap-mode",                           XTK_PROP_KIND_ENUM,     0u, STATE | XTK_INVALIDATE_PAINT,                                                                    XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_PREV_VISIBILITY]
  = {XTK_PROP_PREV_VISIBILITY,                "previous-button-visibility",          XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_LAYOUT | XTK_INVALIDATE_PAINT,                                                    XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_NEXT_VISIBILITY]
  = {XTK_PROP_NEXT_VISIBILITY,                "next-button-visibility",              XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_LAYOUT | XTK_INVALIDATE_PAINT,                                                    XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_COMPACT_THRESHOLD]
  = {XTK_PROP_COMPACT_THRESHOLD,              "compact-mode-threshold-width",        XTK_PROP_KIND_F32,      0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_EXPANDED_THRESHOLD]
  = {XTK_PROP_EXPANDED_THRESHOLD,             "expanded-mode-threshold-width",       XTK_PROP_KIND_F32,      0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SHOW_MODE] = {XTK_PROP_SHOW_MODE,                      "show-mode",                           XTK_PROP_KIND_ENUM,     0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_OVERLAY_MODE]
  = {XTK_PROP_OVERLAY_MODE,                   "light-dismiss-overlay-mode",          XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_PAINT | STATE,                                                                    XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_OPEN_CLOSE_ANIM]
  = {XTK_PROP_OPEN_CLOSE_ANIM,                "are-open-close-animations-enabled",   XTK_PROP_KIND_BOOL,     0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_OFFSET_X]
  = {XTK_PROP_OFFSET_X,                       "horizontal-offset",                   XTK_PROP_KIND_F32,      0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_OFFSET_Y]
  = {XTK_PROP_OFFSET_Y,                       "vertical-offset",                     XTK_PROP_KIND_F32,      0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_TARGET_ID]
  = {XTK_PROP_TARGET_ID,                      "placement-target-id",                 XTK_PROP_KIND_STRING,   0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MENU_ITEM_KIND]
  = {XTK_PROP_MENU_ITEM_KIND,                 "menu-item-kind",                      XTK_PROP_KIND_ENUM,     0u, STATE | XTK_INVALIDATE_PAINT,                                                                    XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_PRIMARY_ENABLED]
  = {XTK_PROP_PRIMARY_ENABLED,                "is-primary-button-enabled",           XTK_PROP_KIND_BOOL,     0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SECONDARY_ENABLED]
  = {XTK_PROP_SECONDARY_ENABLED,              "is-secondary-button-enabled",         XTK_PROP_KIND_BOOL,     0u, STATE,                                                                                           XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_FULL_SIZE]
  = {XTK_PROP_FULL_SIZE,                      "full-size-desired",                   XTK_PROP_KIND_BOOL,     0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_CONSTRAIN_TO_ROOT]
  = {XTK_PROP_CONSTRAIN_TO_ROOT,              "should-constrain-to-root-bounds",     XTK_PROP_KIND_BOOL,     0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_ICON_VISIBLE]
  = {XTK_PROP_ICON_VISIBLE,                   "is-icon-visible",                     XTK_PROP_KIND_BOOL,     0u, GEOMETRY | XTK_INVALIDATE_PAINT,                                                                 XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_EXPAND_DIRECTION]
  = {XTK_PROP_EXPAND_DIRECTION,               "expand-direction",                    XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_LAYOUT | XTK_INVALIDATE_PAINT,                                                    XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_HERO_PLACEMENT]
  = {XTK_PROP_HERO_PLACEMENT,                 "hero-content-placement",              XTK_PROP_KIND_ENUM,     0u, GEOMETRY | XTK_INVALIDATE_PAINT,                                                                 XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_DAY_VISIBLE]
  = {XTK_PROP_DAY_VISIBLE,                    "day-visible",                         XTK_PROP_KIND_BOOL,     0u, XTK_INVALIDATE_LAYOUT | XTK_INVALIDATE_PAINT,                                                    XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MONTH_VISIBLE]
  = {XTK_PROP_MONTH_VISIBLE,                  "month-visible",                       XTK_PROP_KIND_BOOL,     0u, XTK_INVALIDATE_LAYOUT | XTK_INVALIDATE_PAINT,                                                    XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_YEAR_VISIBLE]
  = {XTK_PROP_YEAR_VISIBLE,                   "year-visible",                        XTK_PROP_KIND_BOOL,     0u, XTK_INVALIDATE_LAYOUT | XTK_INVALIDATE_PAINT,                                                    XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_DAY_FORMAT]
  = {XTK_PROP_DAY_FORMAT,                     "day-format",                          XTK_PROP_KIND_STRING,   0u, CONTENT,                                                                                         XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MONTH_FORMAT]
  = {XTK_PROP_MONTH_FORMAT,                   "month-format",                        XTK_PROP_KIND_STRING,   0u, CONTENT,                                                                                         XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_YEAR_FORMAT]
  = {XTK_PROP_YEAR_FORMAT,                    "year-format",                         XTK_PROP_KIND_STRING,   0u, CONTENT,                                                                                         XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_CALENDAR_ID]
  = {XTK_PROP_CALENDAR_ID,                    "calendar-identifier",                 XTK_PROP_KIND_STRING,   0u, CONTENT,                                                                                         XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_WEEKS_IN_VIEW]
  = {XTK_PROP_WEEKS_IN_VIEW,                  "number-of-weeks-in-view",             XTK_PROP_KIND_I32,      0u, GEOMETRY | XTK_INVALIDATE_PAINT,                                                                 XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_OUT_OF_SCOPE_ENABLED]
  = {XTK_PROP_OUT_OF_SCOPE_ENABLED,           "is-out-of-scope-enabled",             XTK_PROP_KIND_BOOL,     0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_TODAY_HIGHLIGHTED]
  = {XTK_PROP_TODAY_HIGHLIGHTED,              "is-today-highlighted",                XTK_PROP_KIND_BOOL,     0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_GROUP_LABEL_VISIBLE]
  = {XTK_PROP_GROUP_LABEL_VISIBLE,            "is-group-label-visible",              XTK_PROP_KIND_BOOL,     0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_DAY_OF_WEEK_FORMAT]
  = {XTK_PROP_DAY_OF_WEEK_FORMAT,             "day-of-week-format",                  XTK_PROP_KIND_STRING,   0u, CONTENT,                                                                                         XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SELECTED_DATES]
  = {XTK_PROP_SELECTED_DATES,                 "selected-dates",                      XTK_PROP_KIND_BYTES,    0u, STATE | XTK_INVALIDATE_PAINT,                                                                    XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_BLACKOUT_DATES]
  = {XTK_PROP_BLACKOUT_DATES,                 "blackout-dates",                      XTK_PROP_KIND_BYTES,    0u, STATE | XTK_INVALIDATE_PAINT,                                                                    XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_DENSITY_BARS]
  = {XTK_PROP_DENSITY_BARS,                   "density-bars",                        XTK_PROP_KIND_BYTES,    0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_PREV_COLOR]
  = {XTK_PROP_PREV_COLOR,                     "previous-color",                      XTK_PROP_KIND_COLOR,    0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_HAS_PREV_COLOR]
  = {XTK_PROP_HAS_PREV_COLOR,                 "has-previous-color",                  XTK_PROP_KIND_BOOL,     0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SPECTRUM_VISIBLE]
  = {XTK_PROP_SPECTRUM_VISIBLE,               "is-color-spectrum-visible",           XTK_PROP_KIND_BOOL,     0u, GEOMETRY | XTK_INVALIDATE_PAINT,                                                                 XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_COLOR_PREVIEW_VISIBLE]
  = {XTK_PROP_COLOR_PREVIEW_VISIBLE,          "is-color-preview-visible",            XTK_PROP_KIND_BOOL,     0u, GEOMETRY | XTK_INVALIDATE_PAINT,                                                                 XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_COLOR_SLIDER_VISIBLE]
  = {XTK_PROP_COLOR_SLIDER_VISIBLE,           "is-color-slider-visible",             XTK_PROP_KIND_BOOL,     0u, GEOMETRY | XTK_INVALIDATE_PAINT,                                                                 XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_ALPHA_SLIDER_VISIBLE]
  = {XTK_PROP_ALPHA_SLIDER_VISIBLE,           "is-alpha-slider-visible",             XTK_PROP_KIND_BOOL,     0u, GEOMETRY | XTK_INVALIDATE_PAINT,                                                                 XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_CHANNEL_INPUT_VISIBLE]
  = {XTK_PROP_CHANNEL_INPUT_VISIBLE,          "is-color-channel-text-input-visible", XTK_PROP_KIND_BOOL,     0u, GEOMETRY | XTK_INVALIDATE_PAINT,                                                                 XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_ALPHA_INPUT_VISIBLE]
  = {XTK_PROP_ALPHA_INPUT_VISIBLE,            "is-alpha-text-input-visible",         XTK_PROP_KIND_BOOL,     0u, GEOMETRY | XTK_INVALIDATE_PAINT,                                                                 XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_HEX_INPUT_VISIBLE]
  = {XTK_PROP_HEX_INPUT_VISIBLE,              "is-hex-input-visible",                XTK_PROP_KIND_BOOL,     0u, GEOMETRY | XTK_INVALIDATE_PAINT,                                                                 XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SPECTRUM_SHAPE]
  = {XTK_PROP_SPECTRUM_SHAPE,                 "color-spectrum-shape",                XTK_PROP_KIND_ENUM,     0u, XTK_INVALIDATE_PAINT | XTK_INVALIDATE_HIT_TEST,                                                  XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MIN_HUE]
  = {XTK_PROP_MIN_HUE,                        "min-hue",                             XTK_PROP_KIND_I32,      0u, STATE | XTK_INVALIDATE_PAINT,                                                                    XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MAX_HUE]
  = {XTK_PROP_MAX_HUE,                        "max-hue",                             XTK_PROP_KIND_I32,      0u, STATE | XTK_INVALIDATE_PAINT,                                                                    XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MIN_SATURATION]
  = {XTK_PROP_MIN_SATURATION,                 "min-saturation",                      XTK_PROP_KIND_I32,      0u, STATE | XTK_INVALIDATE_PAINT,                                                                    XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MAX_SATURATION]
  = {XTK_PROP_MAX_SATURATION,                 "max-saturation",                      XTK_PROP_KIND_I32,      0u, STATE | XTK_INVALIDATE_PAINT,                                                                    XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MIN_VALUE]
  = {XTK_PROP_MIN_VALUE,                      "min-value",                           XTK_PROP_KIND_I32,      0u, STATE | XTK_INVALIDATE_PAINT,                                                                    XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_MAX_VALUE]
  = {XTK_PROP_MAX_VALUE,                      "max-value",                           XTK_PROP_KIND_I32,      0u, STATE | XTK_INVALIDATE_PAINT,                                                                    XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_SEGMENTED_STYLE]
  = {XTK_PROP_SEGMENTED_STYLE,                "segmented-style",                     XTK_PROP_KIND_ENUM,     0u, GEOMETRY | XTK_INVALIDATE_PAINT,                                                                 XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_CONTENT_ALIGN]
  = {XTK_PROP_CONTENT_ALIGN,                  "content-alignment",                   XTK_PROP_KIND_ENUM,     0u, GEOMETRY | XTK_INVALIDATE_PAINT,                                                                 XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_CLICK_ENABLED]
  = {XTK_PROP_CLICK_ENABLED,                  "is-click-enabled",                    XTK_PROP_KIND_BOOL,     0u, GEOMETRY | XTK_INVALIDATE_PAINT | XTK_INVALIDATE_HIT_TEST,                                       XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_ACTION_ICON]
  = {XTK_PROP_ACTION_ICON,                    "action-icon",                         XTK_PROP_KIND_STRING,   0u, XTK_INVALIDATE_PAINT,                                                                            XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_ACTION_TOOLTIP]
  = {XTK_PROP_ACTION_TOOLTIP,                 "action-icon-tooltip",                 XTK_PROP_KIND_STRING,   0u, CONTENT,                                                                                         XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_ACTION_VISIBLE]
  = {XTK_PROP_ACTION_VISIBLE,                 "is-action-icon-visible",              XTK_PROP_KIND_BOOL,     0u, GEOMETRY | XTK_INVALIDATE_PAINT,                                                                 XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_WRAP_THRESHOLD]
  = {XTK_PROP_WRAP_THRESHOLD,                 "wrap-threshold",                      XTK_PROP_KIND_F32,      0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
  [XTK_PROP_WRAP_NO_ICON_THRESHOLD]
  = {XTK_PROP_WRAP_NO_ICON_THRESHOLD,         "wrap-no-icon-threshold",              XTK_PROP_KIND_F32,      0u, GEOMETRY,                                                                                        XTK_RESOURCE_TYPE_INVALID},
};

static XtkEventDesc const events [XTK_EVENT_STANDARD_COUNT] = {
  [XTK_EVENT_INVOKE] = {XTK_EVENT_INVOKE,            "invoke",                          XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_NONE      },
  [XTK_EVENT_CHANGE_BOOL]
  = {XTK_EVENT_CHANGE_BOOL,       "change-bool",                     XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_BOOL      },
  [XTK_EVENT_CHANGE_F32] = {XTK_EVENT_CHANGE_F32,        "change-f32",                      XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_F32       },
  [XTK_EVENT_CHANGE_F64] = {XTK_EVENT_CHANGE_F64,        "change-f64",                      XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_F64       },
  [XTK_EVENT_CHANGE_STRING]
  = {XTK_EVENT_CHANGE_STRING,     "change-string",                   XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_STRING    },
  [XTK_EVENT_SELECT] = {XTK_EVENT_SELECT,            "select",                          XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_I32       },
  [XTK_EVENT_CLOSE]  = {XTK_EVENT_CLOSE,             "close",                           XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_I32       },
  [XTK_EVENT_TOGGLE] = {XTK_EVENT_TOGGLE,            "toggle",                          XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_BOOL      },
  [XTK_EVENT_QUERY]  = {XTK_EVENT_QUERY,             "query",                           XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_QUERY     },
  [XTK_EVENT_RATING_CHANGED]
  = {XTK_EVENT_RATING_CHANGED,    "rating-changed",                  XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_RATING    },
  [XTK_EVENT_REFRESH] = {XTK_EVENT_REFRESH,           "refresh",                         XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_I32       },
  [XTK_EVENT_TREE_EXPAND]
  = {XTK_EVENT_TREE_EXPAND,       "tree-expand",                     XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_INDEX_BOOL},
  [XTK_EVENT_TREE_SELECT]
  = {XTK_EVENT_TREE_SELECT,       "tree-select",                     XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_INDEX_BOOL},
  [XTK_EVENT_CHANGE_I32] = {XTK_EVENT_CHANGE_I32,        "change-i32",                      XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_I32       },
  [XTK_EVENT_CHANGE_RANGE]
  = {XTK_EVENT_CHANGE_RANGE,      "change-range",                    XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_RANGE     },
  [XTK_EVENT_SUBMIT_STRING]
  = {XTK_EVENT_SUBMIT_STRING,     "submit-string",                   XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_STRING    },
  [XTK_EVENT_VALUE_CHANGED]
  = {XTK_EVENT_VALUE_CHANGED,     "value-changed",                   XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_I32       },
  [XTK_EVENT_DATE_SELECT]
  = {XTK_EVENT_DATE_SELECT,       "date-select",                     XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_INDEX_BOOL},
  [XTK_EVENT_REALIZE] = {XTK_EVENT_REALIZE,           "realize",                         XTK_EVENT_ROUTE_TARGET,         XTK_EVENT_PAYLOAD_WINDOW    },
  [XTK_EVENT_SCROLL]  = {XTK_EVENT_SCROLL,            "scroll",                          XTK_EVENT_ROUTE_TARGET,         XTK_EVENT_PAYLOAD_SCROLL    },
  [XTK_EVENT_SCROLL_COMPLETED]
  = {XTK_EVENT_SCROLL_COMPLETED,  "scroll-completed",                XTK_EVENT_ROUTE_TARGET,         XTK_EVENT_PAYLOAD_SCROLL    },
  [XTK_EVENT_RESIZE]  = {XTK_EVENT_RESIZE,            "resize",                          XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_F32       },
  [XTK_EVENT_FIT]     = {XTK_EVENT_FIT,               "fit",                             XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_NONE      },
  [XTK_EVENT_REORDER] = {XTK_EVENT_REORDER,           "reorder",                         XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_I32       },
  [XTK_EVENT_OPEN]    = {XTK_EVENT_OPEN,              "open",                            XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_BOOL      },
  [XTK_EVENT_THUMB_DRAG_START]
  = {XTK_EVENT_THUMB_DRAG_START,  "thumb-drag-start",                XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_I32       },
  [XTK_EVENT_THUMB_DRAG_END]
  = {XTK_EVENT_THUMB_DRAG_END,    "thumb-drag-end",                  XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_I32       },
  [XTK_EVENT_DRAG_HOVER] = {XTK_EVENT_DRAG_HOVER,        "drag-hover",                      XTK_EVENT_ROUTE_TARGET,         XTK_EVENT_PAYLOAD_BOOL      },
  [XTK_EVENT_DROP_FILES] = {XTK_EVENT_DROP_FILES,        "drop-files",                      XTK_EVENT_ROUTE_TARGET,         XTK_EVENT_PAYLOAD_STRING    },
  [XTK_EVENT_DROP_TEXT]  = {XTK_EVENT_DROP_TEXT,         "drop-text",                       XTK_EVENT_ROUTE_TARGET,         XTK_EVENT_PAYLOAD_STRING    },
  [XTK_EVENT_DRAG_COMPLETED]
  = {XTK_EVENT_DRAG_COMPLETED,    "drag-completed",                  XTK_EVENT_ROUTE_TARGET,         XTK_EVENT_PAYLOAD_I32       },
  [XTK_EVENT_BACK_REQUESTED]
  = {XTK_EVENT_BACK_REQUESTED,    "back-requested",                  XTK_EVENT_ROUTE_TARGET,         XTK_EVENT_PAYLOAD_NONE      },
  [XTK_EVENT_SELECTION_CHANGED]
  = {XTK_EVENT_SELECTION_CHANGED, "selection-changed",               XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_RANGE     },
  [XTK_EVENT_PASTE] = {XTK_EVENT_PASTE,             "paste",                           XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_STRING    },
  [XTK_EVENT_IMAGE_OPENED]
  = {XTK_EVENT_IMAGE_OPENED,      "image-opened",                    XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_NONE      },
  [XTK_EVENT_IMAGE_FAILED]
  = {XTK_EVENT_IMAGE_FAILED,      "image-failed",                    XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_NONE      },
  [XTK_EVENT_MOVE]     = {XTK_EVENT_MOVE,              "move",                            XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_MOVE      },
  [XTK_EVENT_KEY_DOWN] = {XTK_EVENT_KEY_DOWN,          "key-down",                        XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_KEY       },
  [XTK_EVENT_KEY_UP]   = {XTK_EVENT_KEY_UP,            "key-up",                          XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_KEY       },
  [XTK_EVENT_SELECT_RANGES]
  = {XTK_EVENT_SELECT_RANGES,     "select-ranges",                   XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_RANGES    },
  [XTK_EVENT_OPENING] = {XTK_EVENT_OPENING,           "opening",                         XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_NONE      },
  [XTK_EVENT_OPENED]  = {XTK_EVENT_OPENED,            "opened",                          XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_NONE      },
  [XTK_EVENT_CLOSING] = {XTK_EVENT_CLOSING,           "closing",                         XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_NONE      },
  [XTK_EVENT_CLOSED]  = {XTK_EVENT_CLOSED,            "closed",                          XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_NONE      },
  [XTK_EVENT_DISPLAY_CHANGED]
  = {XTK_EVENT_DISPLAY_CHANGED,   "display-mode-changed",            XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_I32       },
  [XTK_EVENT_EXPANDING] = {XTK_EVENT_EXPANDING,         "expanding",                       XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_NONE      },
  [XTK_EVENT_COLLAPSED] = {XTK_EVENT_COLLAPSED,         "collapsed",                       XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_NONE      },
  [XTK_EVENT_OVERFLOW_CHANGING]
  = {XTK_EVENT_OVERFLOW_CHANGING, "dynamic-overflow-items-changing", XTK_EVENT_ROUTE_CAPTURE_BUBBLE, XTK_EVENT_PAYLOAD_I32       },
};

static XtkPropertyId const mirrors [XTK_EVENT_STANDARD_COUNT][XTK_MIRROR_CANDIDATES] = {
  [XTK_EVENT_CHANGE_BOOL]       = {XTK_PROP_CHECKED},
  [XTK_EVENT_CHANGE_F32]        = {XTK_PROP_VALUE_F32},
  [XTK_EVENT_CHANGE_F64]        = {XTK_PROP_VALUE_F64},
  [XTK_EVENT_CHANGE_STRING]     = {XTK_PROP_TEXT},
  [XTK_EVENT_SELECT]            = {XTK_PROP_SELECTED_INDEX},
  [XTK_EVENT_CLOSE]             = {XTK_PROP_OPEN},
  [XTK_EVENT_TOGGLE]            = {XTK_PROP_EXPANDED},
  [XTK_EVENT_RATING_CHANGED]    = {XTK_PROP_VALUE_F64},
  [XTK_EVENT_CHANGE_I32]        = {XTK_PROP_CHECKED, XTK_PROP_INDETERMINATE},
  [XTK_EVENT_CHANGE_RANGE]      = {XTK_PROP_RANGE_START, XTK_PROP_RANGE_END},
  [XTK_EVENT_VALUE_CHANGED]     = {XTK_PROP_DATE, XTK_PROP_TIME, XTK_PROP_COLOR},
  [XTK_EVENT_SCROLL]            = {XTK_PROP_SCROLL_X, XTK_PROP_SCROLL_Y},
  [XTK_EVENT_RESIZE]            = {XTK_PROP_WIDTH},
  [XTK_EVENT_OPEN]              = {XTK_PROP_OPEN},
  [XTK_EVENT_SELECTION_CHANGED] = {XTK_PROP_SELECTION_START, XTK_PROP_SELECTION_LENGTH},
  [XTK_EVENT_SELECT_RANGES]     = {XTK_PROP_SELECTED_RANGES},
};

static XtkEventId const container_events [] = {
  XTK_EVENT_DRAG_HOVER,
  XTK_EVENT_DROP_FILES,
  XTK_EVENT_DROP_TEXT,
  XTK_EVENT_DRAG_COMPLETED,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const text_events [] = {
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const button_events [] = {
  XTK_EVENT_INVOKE,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const toggle_events [] = {
  XTK_EVENT_CHANGE_BOOL,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const checkbox_events [] = {
  XTK_EVENT_CHANGE_BOOL,
  XTK_EVENT_CHANGE_I32,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const radio_events [] = {
  XTK_EVENT_CHANGE_BOOL,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const switch_events [] = {
  XTK_EVENT_CHANGE_BOOL,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const slider_events [] = {
  XTK_EVENT_CHANGE_F32,
  XTK_EVENT_CHANGE_RANGE,
  XTK_EVENT_THUMB_DRAG_START,
  XTK_EVENT_THUMB_DRAG_END,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const textbox_events [] = {
  XTK_EVENT_CHANGE_STRING,
  XTK_EVENT_SELECTION_CHANGED,
  XTK_EVENT_PASTE,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const scroll_events [] = {
  XTK_EVENT_SCROLL,
  XTK_EVENT_SCROLL_COMPLETED,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const image_events [] = {
  XTK_EVENT_IMAGE_OPENED,
  XTK_EVENT_IMAGE_FAILED,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const progress_events [] = {
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const list_events [] = {
  XTK_EVENT_SELECT,
  XTK_EVENT_SELECT_RANGES,
  XTK_EVENT_INVOKE,
  XTK_EVENT_REALIZE,
  XTK_EVENT_SCROLL,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const tab_events [] = {
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const card_events [] = {
  XTK_EVENT_DRAG_HOVER,
  XTK_EVENT_DROP_FILES,
  XTK_EVENT_DROP_TEXT,
  XTK_EVENT_DRAG_COMPLETED,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const divider_events [] = {
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const canvas_events [] = {
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const password_events [] = {
  XTK_EVENT_CHANGE_STRING,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const number_events [] = {
  XTK_EVENT_CHANGE_F64,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const link_events [] = {
  XTK_EVENT_INVOKE,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const repeat_events [] = {
  XTK_EVENT_INVOKE,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const progressring_events [] = {
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const badge_events [] = {
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const tooltip_events [] = {
  XTK_EVENT_OPENED,
  XTK_EVENT_CLOSED,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const flyout_events [] = {
  XTK_EVENT_OPENING,
  XTK_EVENT_OPENED,
  XTK_EVENT_CLOSING,
  XTK_EVENT_CLOSED,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const menufly_events [] = {
  XTK_EVENT_OPENING,
  XTK_EVENT_OPENED,
  XTK_EVENT_CLOSING,
  XTK_EVENT_CLOSED,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const dropdown_events [] = {
  XTK_EVENT_INVOKE,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const split_events [] = {
  XTK_EVENT_INVOKE,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const combo_events [] = {
  XTK_EVENT_SELECT,
  XTK_EVENT_INVOKE,
  XTK_EVENT_SUBMIT_STRING,
  XTK_EVENT_OPEN,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const expander_events [] = {
  XTK_EVENT_TOGGLE,
  XTK_EVENT_EXPANDING,
  XTK_EVENT_COLLAPSED,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const exphead_events [] = {
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const expbody_events [] = {
  XTK_EVENT_DRAG_HOVER,
  XTK_EVENT_DROP_FILES,
  XTK_EVENT_DROP_TEXT,
  XTK_EVENT_DRAG_COMPLETED,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const infobar_events [] = {
  XTK_EVENT_CLOSE,
  XTK_EVENT_INVOKE,
  XTK_EVENT_OPENED,
  XTK_EVENT_CLOSING,
  XTK_EVENT_CLOSED,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const dialog_events [] = {
  XTK_EVENT_CLOSE,
  XTK_EVENT_INVOKE,
  XTK_EVENT_OPENED,
  XTK_EVENT_CLOSING,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const dialogbody_events [] = {
  XTK_EVENT_DRAG_HOVER,
  XTK_EVENT_DROP_FILES,
  XTK_EVENT_DROP_TEXT,
  XTK_EVENT_DRAG_COMPLETED,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const menubar_events [] = {
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const menuitem_events [] = {
  XTK_EVENT_INVOKE,
  XTK_EVENT_CHANGE_BOOL,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const nav_events [] = {
  XTK_EVENT_SELECT,
  XTK_EVENT_INVOKE,
  XTK_EVENT_BACK_REQUESTED,
  XTK_EVENT_TREE_EXPAND,
  XTK_EVENT_OPENING,
  XTK_EVENT_OPENED,
  XTK_EVENT_CLOSING,
  XTK_EVENT_CLOSED,
  XTK_EVENT_DISPLAY_CHANGED,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const navitem_events [] = {
  XTK_EVENT_INVOKE,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const tabs_events [] = {
  XTK_EVENT_SELECT,
  XTK_EVENT_CLOSE,
  XTK_EVENT_INVOKE,
  XTK_EVENT_MOVE,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const tabitem_events [] = {
  XTK_EVENT_INVOKE,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const listitem_events [] = {
  XTK_EVENT_INVOKE,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const listbox_events [] = {
  XTK_EVENT_SELECT,
  XTK_EVENT_SELECT_RANGES,
  XTK_EVENT_INVOKE,
  XTK_EVENT_REALIZE,
  XTK_EVENT_SCROLL,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const gridview_events [] = {
  XTK_EVENT_SELECT,
  XTK_EVENT_SELECT_RANGES,
  XTK_EVENT_INVOKE,
  XTK_EVENT_REALIZE,
  XTK_EVENT_SCROLL,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const repeater_events [] = {
  XTK_EVENT_REALIZE,
  XTK_EVENT_SCROLL,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const itemsview_events [] = {
  XTK_EVENT_SELECT,
  XTK_EVENT_SELECT_RANGES,
  XTK_EVENT_INVOKE,
  XTK_EVENT_REALIZE,
  XTK_EVENT_SCROLL,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const flip_events [] = {
  XTK_EVENT_SELECT,
  XTK_EVENT_INVOKE,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const pips_events [] = {
  XTK_EVENT_SELECT,
  XTK_EVENT_INVOKE,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const suggest_events [] = {
  XTK_EVENT_CHANGE_STRING,
  XTK_EVENT_QUERY,
  XTK_EVENT_SELECT,
  XTK_EVENT_OPEN,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const togglesplit_events [] = {
  XTK_EVENT_INVOKE,
  XTK_EVENT_CHANGE_BOOL,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const radiogroup_events [] = {
  XTK_EVENT_SELECT,
  XTK_EVENT_INVOKE,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const rating_events [] = {
  XTK_EVENT_RATING_CHANGED,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const selector_events [] = {
  XTK_EVENT_SELECT,
  XTK_EVENT_INVOKE,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const selectoritem_events [] = {
  XTK_EVENT_INVOKE,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const breadcrumb_events [] = {
  XTK_EVENT_SELECT,
  XTK_EVENT_INVOKE,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const crumb_events [] = {
  XTK_EVENT_INVOKE,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const teachtip_events [] = {
  XTK_EVENT_CLOSE,
  XTK_EVENT_INVOKE,
  XTK_EVENT_OPENED,
  XTK_EVENT_CLOSING,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const tree_events [] = {
  XTK_EVENT_INVOKE,
  XTK_EVENT_TREE_EXPAND,
  XTK_EVENT_TREE_SELECT,
  XTK_EVENT_REALIZE,
  XTK_EVENT_SCROLL,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const treeitem_events [] = {
  XTK_EVENT_SELECT,
  XTK_EVENT_INVOKE,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const refresh_events [] = {
  XTK_EVENT_REFRESH,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const avatar_events [] = {
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const pager_events [] = {
  XTK_EVENT_SELECT,
  XTK_EVENT_INVOKE,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const splitview_events [] = {
  XTK_EVENT_OPEN,
  XTK_EVENT_OPENING,
  XTK_EVENT_OPENED,
  XTK_EVENT_CLOSING,
  XTK_EVENT_CLOSED,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const splitpane_events [] = {
  XTK_EVENT_DRAG_HOVER,
  XTK_EVENT_DROP_FILES,
  XTK_EVENT_DROP_TEXT,
  XTK_EVENT_DRAG_COMPLETED,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const splitbody_events [] = {
  XTK_EVENT_DRAG_HOVER,
  XTK_EVENT_DROP_FILES,
  XTK_EVENT_DROP_TEXT,
  XTK_EVENT_DRAG_COMPLETED,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const titlebar_events [] = {
  XTK_EVENT_INVOKE,
  XTK_EVENT_TOGGLE,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const scrollbar_events [] = {
  XTK_EVENT_CHANGE_F64,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const looping_events [] = {
  XTK_EVENT_SELECT,
  XTK_EVENT_INVOKE,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const datepicker_events [] = {
  XTK_EVENT_VALUE_CHANGED,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const timepicker_events [] = {
  XTK_EVENT_VALUE_CHANGED,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const calendar_events [] = {
  XTK_EVENT_DATE_SELECT,
  XTK_EVENT_DISPLAY_CHANGED,
  XTK_EVENT_REALIZE,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const colorpicker_events [] = {
  XTK_EVENT_VALUE_CHANGED,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const colheader_events [] = {
  XTK_EVENT_SCROLL,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const colitem_events [] = {
  XTK_EVENT_INVOKE,
  XTK_EVENT_RESIZE,
  XTK_EVENT_FIT,
  XTK_EVENT_REORDER,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const commandbar_events [] = {
  XTK_EVENT_OPEN,
  XTK_EVENT_OPENING,
  XTK_EVENT_OPENED,
  XTK_EVENT_CLOSING,
  XTK_EVENT_CLOSED,
  XTK_EVENT_OVERFLOW_CHANGING,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const appbarbutton_events [] = {
  XTK_EVENT_INVOKE,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const appbartoggle_events [] = {
  XTK_EVENT_CHANGE_BOOL,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const appbarsep_events [] = {
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const appbarelement_events [] = {
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const groupheader_events [] = {
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const navslot_events [] = {
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const frame_events [] = {
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const fonticon_events [] = {
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const rectangle_events [] = {
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const ellipse_events [] = {
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const line_events [] = {
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const polyline_events [] = {
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const polygon_events [] = {
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const path_events [] = {
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const segmented_events [] = {
  XTK_EVENT_SELECT,
  XTK_EVENT_SELECT_RANGES,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const segitem_events [] = {
  XTK_EVENT_INVOKE,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const settingscard_events [] = {
  XTK_EVENT_INVOKE,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};
static XtkEventId const settingsexpander_events [] = {
  XTK_EVENT_TOGGLE,
  XTK_EVENT_EXPANDING,
  XTK_EVENT_COLLAPSED,
  XTK_EVENT_KEY_DOWN,
  XTK_EVENT_KEY_UP,
};

static uint32_t const property_sets [XTK_CTRL_TYPE_COUNT][XTK_PROP_SET_WORDS] = {
  [XTK_CTRL_CONTAINER]
  = {0x01ffcbfeu, 0x00000000u, 0x00000100u, 0x00000000u, 0xe0000000u, 0xffffffc0u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_TEXT]
  = {0x1e000feeu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000f00u, 0xffffff80u, 0x47fff003u, 0x0000000fu, 0x00000180u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_BUTTON]
  = {0x20003feeu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00002000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_TOGGLE]
  = {0x40003feeu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00002000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_CHECKBOX]
  = {0x40003feeu, 0x00000040u, 0x00000000u, 0x00020000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00002000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_RADIO]
  = {0x40003feeu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00012000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_SWITCH]
  = {0x40003feeu, 0x00000000u, 0x00000000u, 0x00800000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00062000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_SLIDER]
  = {0x80005beeu, 0x00000007u, 0x000000f8u, 0x00b80000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00380000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_TEXTBOX]
  = {0x08001feeu, 0x00000008u, 0x00000000u, 0x00800001u, 0x00000480u, 0xffffff80u, 0x07fff003u, 0x7000000fu, 0x00000060u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_SCROLL]
  = {0x01ffcbfeu, 0x00000000u, 0x00000100u, 0x00000000u, 0x00006000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x000001f8u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_IMAGE]
  = {0x00000beeu, 0x00000030u, 0x00000000u, 0x00000000u, 0x00000000u, 0xffffffbcu, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_PROGRESS]
  = {0x803c0beeu, 0x00000043u, 0x00000000u, 0x00040000u, 0x00000040u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_LIST]
  = {0x00001beeu, 0x0087e800u, 0x00000000u, 0x00000000u, 0x00007000u, 0xffffff83u, 0x07fff003u, 0x0000001fu, 0x00000000u, 0x00000e00u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_TAB]
  = {0x00000bfeu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_CARD]
  = {0x01ffcbfeu, 0x00000000u, 0x00000100u, 0x00000000u, 0xe0000000u, 0xffffffc0u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_DIVIDER]
  = {0x00000bfeu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_CANVAS]
  = {0x00000bfeu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000002fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_PASSWORD]
  = {0x00001feeu, 0x00000008u, 0x00000000u, 0x00800000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0xb000000fu, 0x00000001u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_NUMBER]
  = {0x08001beeu, 0x00000788u, 0x00000000u, 0x00800010u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x1000000fu, 0x0000001eu, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_LINK]
  = {0x00001feeu, 0x00000000u, 0x00000000u, 0x00001000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00002000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_REPEAT]
  = {0x20003feeu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x0000e000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_PROGRESSRING]
  = {0x80000beeu, 0x00000043u, 0x00000000u, 0x00040000u, 0x00000020u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_BADGE]
  = {0x00002bfeu, 0x00000000u, 0x000c0000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_TOOLTIP]
  = {0x00001feeu, 0x02000000u, 0x00200000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x1f800000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_FLYOUT]
  = {0x00001feeu, 0x02000000u, 0x00200000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x1f800000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_MENUFLY]
  = {0x00001feeu, 0x02000000u, 0x00200000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x1f800000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_DROPDOWN]
  = {0x20003feeu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00002000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_SPLIT]
  = {0x20003feeu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00002000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_COMBO]
  = {0x00001feeu, 0x02004808u, 0x00000000u, 0x00c00000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x1000000fu, 0x00000600u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_EXPANDER]
  = {0x00000feeu, 0x01400000u, 0x00000000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000008u, 0x00000000u},
  [XTK_CTRL_EXPHEAD]
  = {0x40003feeu, 0x00401000u, 0x00000000u, 0x00000000u, 0x10000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00010000u, 0x20000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_EXPBODY]
  = {0x01ffcbfeu, 0x00000000u, 0x00000100u, 0x00000000u, 0xe0000000u, 0xffffffc0u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_INFOBAR]
  = {0x00002feeu, 0x1e000000u, 0x00002000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000004u, 0x00000000u},
  [XTK_CTRL_DIALOG]
  = {0x00000ffeu, 0x13000000u, 0x00001c00u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff00bu, 0x0000000fu, 0x00000000u, 0xc0000004u, 0x00000001u, 0x00000000u},
  [XTK_CTRL_DIALOGBODY]
  = {0x01ffcbfeu, 0x00000000u, 0x00000100u, 0x00000000u, 0xe0000000u, 0xffffffc0u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_MENUBAR]
  = {0x00000bfeu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_MENUITEM]
  = {0x40003feeu, 0x00401000u, 0x00000000u, 0x00000000u, 0x10000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00010000u, 0x20000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_NAV]
  = {0x00001beeu, 0x00000800u, 0x00100002u, 0x000001c0u, 0x00000000u, 0xffffff80u, 0x07fffec3u, 0x0000000fu, 0x00000000u, 0x00600400u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_NAVITEM]
  = {0x40003feeu, 0x00401000u, 0x00000000u, 0x00000000u, 0x10000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00010000u, 0x20000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_TABS]
  = {0x00001beeu, 0x00006800u, 0x00000000u, 0x00002000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x0003c000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_TABITEM]
  = {0x40003feeu, 0x00401000u, 0x00000000u, 0x00000000u, 0x10000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00010000u, 0x20000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_LISTITEM]
  = {0x40003feeu, 0x00401000u, 0x00000000u, 0x00000000u, 0x10000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00010000u, 0x20000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_LISTBOX] = {0x00001beeu, 0x0087e800u, 0x00000000u, 0x00000000u, 0x00007000u, 0xffffff82u, 0x07fff003u, 0x0000001fu, 0x00000000u, 0x00000e00u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_GRIDVIEW]
  = {0x00001beeu, 0x0087e800u, 0x00000000u, 0x00000000u, 0x00007000u, 0xffffff83u, 0x07fff003u, 0x0000001fu, 0x00000000u, 0x00000e00u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_REPEATER]
  = {0x00001beeu, 0x0087a800u, 0x00000000u, 0x00000000u, 0x00007000u, 0xffffff82u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000e00u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_ITEMSVIEW]
  = {0x00021beeu, 0x008fa800u, 0x00000000u, 0x00000000u, 0x00007000u, 0xffffff80u, 0x07fff003u, 0x0000001fu, 0x00000000u, 0x00000e00u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_FLIP]
  = {0x00004beeu, 0x00000800u, 0x00000000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_PIPS]
  = {0x00004beeu, 0x00302800u, 0x00000000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x001c0000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_SUGGEST]
  = {0x00003feeu, 0x02004008u, 0x00000000u, 0x00800000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x1000000fu, 0x00001800u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_TOGGLESPLIT]
  = {0x40003feeu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00002000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_RADIOGROUP]
  = {0x00001beeu, 0x00022800u, 0x00000000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_RATING]
  = {0x00001ffeu, 0x00000280u, 0x00000000u, 0x00000c03u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0xffc00000u, 0x00000003u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_SELECTOR]
  = {0x00001beeu, 0x00006800u, 0x00000000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_SELECTORITEM]
  = {0x40003feeu, 0x00401000u, 0x00000000u, 0x00000000u, 0x10000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00010000u, 0x20000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_BREADCRUMB]
  = {0x00001beeu, 0x00006800u, 0x00000000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_CRUMB]
  = {0x40003feeu, 0x00401000u, 0x00000000u, 0x00000000u, 0x10000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00010000u, 0x20000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_TEACHTIP]
  = {0x00002ffeu, 0x02000000u, 0x70603200u, 0x00000200u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000012u, 0x00000000u},
  [XTK_CTRL_TREE]
  = {0x00001beeu, 0x0086e800u, 0x00000000u, 0x00000000u, 0x00007000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00003000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_TREEITEM]
  = {0x40003feeu, 0x00401000u, 0x00000000u, 0x00000000u, 0x10000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00010000u, 0x20000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_REFRESH]
  = {0x00000beeu, 0xe0000000u, 0x00000001u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_AVATAR]
  = {0x00000ffeu, 0x00000030u, 0x800b0000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff033u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_PAGER]
  = {0x00000bfeu, 0x00002800u, 0x0790c000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff007u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_SPLITVIEW]
  = {0x007e4bfeu, 0x02000000u, 0x08100000u, 0x00000180u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x01000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_SPLITPANE] = {0x01ffcbfeu, 0x00000000u, 0x00000100u, 0x00000000u, 0xe0000000u, 0xffffffc0u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_SPLITBODY]
  = {0x01ffcbfeu, 0x00000000u, 0x00000100u, 0x00000000u, 0xe0000000u, 0xffffffc0u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_TITLEBAR]
  = {0x00003ffeu, 0x00000010u, 0x00000200u, 0x0000006cu, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_SCROLLBAR]
  = {0x00005beeu, 0x00000380u, 0x000000c0u, 0x0000c000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_LOOPING]
  = {0x00001beeu, 0x0001e800u, 0x00000000u, 0x00010000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_LOOPITEM]
  = {0x00003feeu, 0x00401000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_DATEPICKER]
  = {0x00001beeu, 0x00000000u, 0x00000000u, 0x0d800000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000fe0u, 0x00000000u},
  [XTK_CTRL_TIMEPICKER]
  = {0x00001beeu, 0x00000000u, 0x00000000u, 0x82800000u, 0x00000001u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_PICKERFLYOUT]
  = {0x00003feeu, 0x00401000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_CALENDAR]
  = {0x00001beeu, 0x00040000u, 0x00100000u, 0x71000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x000ff000u, 0x00000000u},
  [XTK_CTRL_CALDAY]
  = {0x00003feeu, 0x00401000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_COLORPICKER]
  = {0x00001beeu, 0x00000000u, 0x00000000u, 0x00000000u, 0x0000001eu, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0xfff00000u, 0x0000000fu},
  [XTK_CTRL_COLORSPECTRUM]
  = {0x00003feeu, 0x00401000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_COLORSLIDER]
  = {0x00003feeu, 0x00401000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_COLHEADER]
  = {0x00000bfeu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00002000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_COLITEM]
  = {0x083c1c02u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00078000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_COMMANDBAR]
  = {0x00001beeu, 0x02000000u, 0x00000000u, 0x00000000u, 0x01f80000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_APPBARBUTTON]
  = {0x00003feeu, 0x00000000u, 0x00000000u, 0x00000000u, 0x1e000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00002000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_APPBARTOGGLE]
  = {0x40003feeu, 0x00000000u, 0x00000000u, 0x00000000u, 0x1e000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00002000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_APPBARSEP]
  = {0x00000beeu, 0x00000000u, 0x00000000u, 0x00000000u, 0x06000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_APPBARELEMENT] = {0x003c1beeu, 0x00000000u, 0x00000000u, 0x00000000u, 0x06000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_CMDMORE]
  = {0x00000beeu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_COLBUTTON]
  = {0x00000beeu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_GROUPHEADER]
  = {0x00000bfeu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_COMBOITEM]
  = {0x00001feeu, 0x00001000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_SUGGESTITEM]
  = {0x00001feeu, 0x00001000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_MENUPRESENTER]
  = {0x00001feeu, 0x00001000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_MENUROW]
  = {0x00001feeu, 0x00001000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_CMDOVF]
  = {0x00001feeu, 0x00001000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_CMDOVFROW]
  = {0x00001feeu, 0x00001000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_NAVSLOT]
  = {0x0000003eu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x07fff100u, 0x0000000eu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_FRAME]
  = {0x0000003eu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x3ffff000u, 0x0000000eu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_FONTICON]
  = {0x16002beeu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0xc7fff003u, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_RECTANGLE]
  = {0x00000beeu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x001fffcfu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_ELLIPSE]
  = {0x00000beeu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0007ffcfu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_LINE]
  = {0x00000beeu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x01e7ffcfu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_POLYLINE]
  = {0x00000beeu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0607ffcfu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_POLYGON]
  = {0x00000beeu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0607ffcfu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_PATH]
  = {0x00000beeu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0807ffcfu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_SEGMENTED]
  = {0x00005beeu, 0x00046800u, 0x00000000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x0000001fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000010u},
  [XTK_CTRL_SEGITEM] = {0x40003feeu, 0x00401000u, 0x00000000u, 0x00000000u, 0x10000000u, 0xffffff80u, 0x07fff003u, 0x0000000fu, 0x00010000u, 0x20000000u, 0x00000000u, 0x00000000u},
  [XTK_CTRL_SETTINGSCARD]
  = {0x00003feeu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x1000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000fe0u},
  [XTK_CTRL_SETTINGSEXPANDER]
  = {0x00003feeu, 0x00400000u, 0x00000000u, 0x00000000u, 0x00000000u, 0xffffff80u, 0x07fff003u, 0x1000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000c00u},
  [XTK_CTRL_SETTINGSPART]
  = {0x00000400u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u},
};

static XtkCtrlDesc const
				  controls
					[XTK_CTRL_TYPE_COUNT] = {
					  [XTK_CTRL_CONTAINER]
                      = {XTK_CTRL_CONTAINER,        "container",                      property_sets [XTK_CTRL_CONTAINER],        container_events,        COUNT_OF(container_events),        {XTK_ACCESS_ROLE_GROUP, false, false},     NULL, 0u, TREE, TREE},
					  [XTK_CTRL_TEXT]
                      = {XTK_CTRL_TEXT,             "text",                           property_sets [XTK_CTRL_TEXT],             text_events,             COUNT_OF(text_events),             {XTK_ACCESS_ROLE_TEXT, false, false},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_BUTTON]
                      = {XTK_CTRL_BUTTON,           "button",                         property_sets [XTK_CTRL_BUTTON],           button_events,           COUNT_OF(button_events),           {XTK_ACCESS_ROLE_BUTTON, true, true},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_TOGGLE]
                      = {XTK_CTRL_TOGGLE,           "toggle-button",                  property_sets [XTK_CTRL_TOGGLE],           toggle_events,           COUNT_OF(toggle_events),           {XTK_ACCESS_ROLE_BUTTON, true, true},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_CHECKBOX]
                      = {XTK_CTRL_CHECKBOX,         "checkbox",                       property_sets [XTK_CTRL_CHECKBOX],         checkbox_events,         COUNT_OF(checkbox_events),         {XTK_ACCESS_ROLE_CHECKBOX, true, true},    NULL, 0u, TREE, TREE},
					  [XTK_CTRL_RADIO]
                      = {XTK_CTRL_RADIO,            "radio",                          property_sets [XTK_CTRL_RADIO],            radio_events,            COUNT_OF(radio_events),            {XTK_ACCESS_ROLE_RADIO, true, true},       NULL, 0u, TREE, TREE},
					  [XTK_CTRL_SWITCH]
                      = {XTK_CTRL_SWITCH,           "switch",                         property_sets [XTK_CTRL_SWITCH],           switch_events,           COUNT_OF(switch_events),           {XTK_ACCESS_ROLE_CHECKBOX, true, true},    NULL, 0u, TREE, TREE},
					  [XTK_CTRL_SLIDER] = {XTK_CTRL_SLIDER,           "slider",                         property_sets [XTK_CTRL_SLIDER],           slider_events,           COUNT_OF(slider_events),           {XTK_ACCESS_ROLE_SLIDER, true, true},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_TEXTBOX]
                      = {XTK_CTRL_TEXTBOX,          "text-input",                     property_sets [XTK_CTRL_TEXTBOX],          textbox_events,          COUNT_OF(textbox_events),          {XTK_ACCESS_ROLE_EDIT, true, true},        NULL, 0u, TREE, TREE},
					  [XTK_CTRL_SCROLL]
                      = {XTK_CTRL_SCROLL,           "scroll",                         property_sets [XTK_CTRL_SCROLL],           scroll_events,           COUNT_OF(scroll_events),           {XTK_ACCESS_ROLE_GROUP, true, true},       NULL, 0u, TREE, TREE},
					  [XTK_CTRL_IMAGE]
                      = {XTK_CTRL_IMAGE,            "image",                          property_sets [XTK_CTRL_IMAGE],            image_events,            COUNT_OF(image_events),            {XTK_ACCESS_ROLE_IMAGE, false, false},     NULL, 0u, TREE, TREE},
					  [XTK_CTRL_PROGRESS]
                      = {XTK_CTRL_PROGRESS,         "progress",                       property_sets [XTK_CTRL_PROGRESS],         progress_events,         COUNT_OF(progress_events),         {XTK_ACCESS_ROLE_NONE, false, false},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_LIST]
                      = {XTK_CTRL_LIST,             "list",                           property_sets [XTK_CTRL_LIST],             list_events,             COUNT_OF(list_events),             {XTK_ACCESS_ROLE_LIST, true, true},        NULL, 0u, TREE, TREE},
					  [XTK_CTRL_TAB]
                      = {XTK_CTRL_TAB,              "tab",                            property_sets [XTK_CTRL_TAB],              tab_events,              COUNT_OF(tab_events),              {XTK_ACCESS_ROLE_GROUP, true, true},       NULL, 0u, TREE, TREE},
					  [XTK_CTRL_CARD]
                      = {XTK_CTRL_CARD,             "card",                           property_sets [XTK_CTRL_CARD],             card_events,             COUNT_OF(card_events),             {XTK_ACCESS_ROLE_GROUP, false, false},     NULL, 0u, TREE, TREE},
					  [XTK_CTRL_DIVIDER]
                      = {XTK_CTRL_DIVIDER,          "divider",                        property_sets [XTK_CTRL_DIVIDER],          divider_events,          COUNT_OF(divider_events),          {XTK_ACCESS_ROLE_NONE, false, false},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_CANVAS] = {XTK_CTRL_CANVAS,           "canvas",                         property_sets [XTK_CTRL_CANVAS],           canvas_events,           COUNT_OF(canvas_events),           {XTK_ACCESS_ROLE_NONE, false, false},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_PASSWORD]
                      = {XTK_CTRL_PASSWORD,         "password-box",                   property_sets [XTK_CTRL_PASSWORD],         password_events,         COUNT_OF(password_events),         {XTK_ACCESS_ROLE_EDIT, true, true},        NULL, 0u, TREE, TREE},
					  [XTK_CTRL_NUMBER]
                      = {XTK_CTRL_NUMBER,           "number-box",                     property_sets [XTK_CTRL_NUMBER],           number_events,           COUNT_OF(number_events),           {XTK_ACCESS_ROLE_EDIT, true, true},        NULL, 0u, TREE, TREE},
					  [XTK_CTRL_LINK]
                      = {XTK_CTRL_LINK,             "hyperlink",                      property_sets [XTK_CTRL_LINK],             link_events,             COUNT_OF(link_events),             {XTK_ACCESS_ROLE_BUTTON, true, true},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_REPEAT]
                      = {XTK_CTRL_REPEAT,           "repeat-button",                  property_sets [XTK_CTRL_REPEAT],           repeat_events,           COUNT_OF(repeat_events),           {XTK_ACCESS_ROLE_BUTTON, true, true},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_PROGRESSRING]
                      = {XTK_CTRL_PROGRESSRING,     "progress-ring",                  property_sets [XTK_CTRL_PROGRESSRING],     progressring_events,     COUNT_OF(progressring_events),     {XTK_ACCESS_ROLE_NONE, false, false},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_BADGE] = {XTK_CTRL_BADGE,            "info-badge",                     property_sets [XTK_CTRL_BADGE],            badge_events,            COUNT_OF(badge_events),            {XTK_ACCESS_ROLE_TEXT, false, false},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_TOOLTIP]
                      = {XTK_CTRL_TOOLTIP,          "tooltip",                        property_sets [XTK_CTRL_TOOLTIP],          tooltip_events,          COUNT_OF(tooltip_events),          {XTK_ACCESS_ROLE_NONE, false, false},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_FLYOUT]
                      = {XTK_CTRL_FLYOUT,           "flyout",                         property_sets [XTK_CTRL_FLYOUT],           flyout_events,           COUNT_OF(flyout_events),           {XTK_ACCESS_ROLE_GROUP, true, true},       NULL, 0u, TREE, TREE},
					  [XTK_CTRL_MENUFLY]
                      = {XTK_CTRL_MENUFLY,          "menu-flyout",                    property_sets [XTK_CTRL_MENUFLY],          menufly_events,          COUNT_OF(menufly_events),          {XTK_ACCESS_ROLE_GROUP, true, true},       NULL, 0u, TREE, TREE},
					  [XTK_CTRL_DROPDOWN]
                      = {XTK_CTRL_DROPDOWN,         "dropdown-button",                property_sets [XTK_CTRL_DROPDOWN],         dropdown_events,         COUNT_OF(dropdown_events),         {XTK_ACCESS_ROLE_BUTTON, true, true},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_SPLIT]
                      = {XTK_CTRL_SPLIT,            "split-button",                   property_sets [XTK_CTRL_SPLIT],            split_events,            COUNT_OF(split_events),            {XTK_ACCESS_ROLE_BUTTON, true, true},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_COMBO]
                      = {XTK_CTRL_COMBO,            "combo-box",                      property_sets [XTK_CTRL_COMBO],            combo_events,            COUNT_OF(combo_events),            {XTK_ACCESS_ROLE_EDIT, true, true},        NULL, 0u, TREE, TREE},
					  [XTK_CTRL_EXPANDER]
                      = {XTK_CTRL_EXPANDER,         "expander",                       property_sets [XTK_CTRL_EXPANDER],         expander_events,         COUNT_OF(expander_events),         {XTK_ACCESS_ROLE_GROUP, true, true},       NULL, 0u, TREE, TREE},
					  [XTK_CTRL_EXPHEAD]
                      = {XTK_CTRL_EXPHEAD,          "expander-header",                property_sets [XTK_CTRL_EXPHEAD],          exphead_events,          COUNT_OF(exphead_events),          {XTK_ACCESS_ROLE_BUTTON, true, true},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_EXPBODY]
                      = {XTK_CTRL_EXPBODY,          "expander-content",               property_sets [XTK_CTRL_EXPBODY],          expbody_events,          COUNT_OF(expbody_events),          {XTK_ACCESS_ROLE_GROUP, false, false},     NULL, 0u, TREE, TREE},
					  [XTK_CTRL_INFOBAR]
                      = {XTK_CTRL_INFOBAR,          "info-bar",                       property_sets [XTK_CTRL_INFOBAR],          infobar_events,          COUNT_OF(infobar_events),          {XTK_ACCESS_ROLE_GROUP, true, true},       NULL, 0u, TREE, TREE},
					  [XTK_CTRL_DIALOG]
                      = {XTK_CTRL_DIALOG,           "content-dialog",                 property_sets [XTK_CTRL_DIALOG],           dialog_events,           COUNT_OF(dialog_events),           {XTK_ACCESS_ROLE_GROUP, true, true},       NULL, 0u, TREE, TREE},
					  [XTK_CTRL_DIALOGBODY]
                      = {XTK_CTRL_DIALOGBODY,       "dialog-content",                 property_sets [XTK_CTRL_DIALOGBODY],       dialogbody_events,       COUNT_OF(dialogbody_events),       {XTK_ACCESS_ROLE_GROUP, false, false},     NULL, 0u, TREE, TREE},
					  [XTK_CTRL_MENUBAR]
                      = {XTK_CTRL_MENUBAR,          "menu-bar",                       property_sets [XTK_CTRL_MENUBAR],          menubar_events,          COUNT_OF(menubar_events),          {XTK_ACCESS_ROLE_GROUP, true, true},       NULL, 0u, TREE, TREE},
					  [XTK_CTRL_MENUITEM] = {XTK_CTRL_MENUITEM,         "menu-flyout-item",               property_sets [XTK_CTRL_MENUITEM],         menuitem_events,         COUNT_OF(menuitem_events),         {XTK_ACCESS_ROLE_BUTTON, true, true},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_NAV]
                      = {XTK_CTRL_NAV,              "nav-view",                       property_sets [XTK_CTRL_NAV],              nav_events,              COUNT_OF(nav_events),              {XTK_ACCESS_ROLE_GROUP, true, true},       NULL, 0u, TREE, TREE},
					  [XTK_CTRL_NAVITEM]
                      = {XTK_CTRL_NAVITEM,          "nav-view-item",                  property_sets [XTK_CTRL_NAVITEM],          navitem_events,          COUNT_OF(navitem_events),          {XTK_ACCESS_ROLE_LIST_ITEM, true, true},   NULL, 0u, TREE, TREE},
					  [XTK_CTRL_TABS]
                      = {XTK_CTRL_TABS,             "tab-view",                       property_sets [XTK_CTRL_TABS],             tabs_events,             COUNT_OF(tabs_events),             {XTK_ACCESS_ROLE_GROUP, true, true},       NULL, 0u, TREE, TREE},
					  [XTK_CTRL_TABITEM]
                      = {XTK_CTRL_TABITEM,          "tab-view-item",                  property_sets [XTK_CTRL_TABITEM],          tabitem_events,          COUNT_OF(tabitem_events),          {XTK_ACCESS_ROLE_LIST_ITEM, true, true},   NULL, 0u, TREE, TREE},
					  [XTK_CTRL_LISTITEM]
                      = {XTK_CTRL_LISTITEM,         "list-item",                      property_sets [XTK_CTRL_LISTITEM],         listitem_events,         COUNT_OF(listitem_events),         {XTK_ACCESS_ROLE_LIST_ITEM, true, true},   NULL, 0u, TREE, TREE},
					  [XTK_CTRL_LISTBOX]
                      = {XTK_CTRL_LISTBOX,          "list-box",                       property_sets [XTK_CTRL_LISTBOX],          listbox_events,          COUNT_OF(listbox_events),          {XTK_ACCESS_ROLE_LIST, true, true},        NULL, 0u, TREE, TREE},
					  [XTK_CTRL_GRIDVIEW]
                      = {XTK_CTRL_GRIDVIEW,         "grid-view",                      property_sets [XTK_CTRL_GRIDVIEW],         gridview_events,         COUNT_OF(gridview_events),         {XTK_ACCESS_ROLE_LIST, true, true},        NULL, 0u, TREE, TREE},
					  [XTK_CTRL_REPEATER]
                      = {XTK_CTRL_REPEATER,         "items-repeater",                 property_sets [XTK_CTRL_REPEATER],         repeater_events,         COUNT_OF(repeater_events),         {XTK_ACCESS_ROLE_LIST, false, false},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_ITEMSVIEW]
                      = {XTK_CTRL_ITEMSVIEW,        "items-view",                     property_sets [XTK_CTRL_ITEMSVIEW],        itemsview_events,        COUNT_OF(itemsview_events),        {XTK_ACCESS_ROLE_LIST, true, true},        NULL, 0u, TREE, TREE},
					  [XTK_CTRL_FLIP]
                      = {XTK_CTRL_FLIP,             "flip-view",                      property_sets [XTK_CTRL_FLIP],             flip_events,             COUNT_OF(flip_events),             {XTK_ACCESS_ROLE_GROUP, true, true},       NULL, 0u, TREE, TREE},
					  [XTK_CTRL_PIPS]
                      = {XTK_CTRL_PIPS,             "pips-pager",                     property_sets [XTK_CTRL_PIPS],             pips_events,             COUNT_OF(pips_events),             {XTK_ACCESS_ROLE_GROUP, true, true},       NULL, 0u, TREE, TREE},
					  [XTK_CTRL_SUGGEST]
                      = {XTK_CTRL_SUGGEST,          "auto-suggest",                   property_sets [XTK_CTRL_SUGGEST],          suggest_events,          COUNT_OF(suggest_events),          {XTK_ACCESS_ROLE_EDIT, true, true},        NULL, 0u, TREE, TREE},
					  [XTK_CTRL_TOGGLESPLIT] = {XTK_CTRL_TOGGLESPLIT,      "toggle-split-button",            property_sets [XTK_CTRL_TOGGLESPLIT],      togglesplit_events,      COUNT_OF(togglesplit_events),      {XTK_ACCESS_ROLE_BUTTON, true, true},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_RADIOGROUP]
                      = {XTK_CTRL_RADIOGROUP,       "radio-buttons",                  property_sets [XTK_CTRL_RADIOGROUP],       radiogroup_events,       COUNT_OF(radiogroup_events),       {XTK_ACCESS_ROLE_GROUP, true, true},       NULL, 0u, TREE, TREE},
					  [XTK_CTRL_RATING]
                      = {XTK_CTRL_RATING,           "rating",                         property_sets [XTK_CTRL_RATING],           rating_events,           COUNT_OF(rating_events),           {XTK_ACCESS_ROLE_SLIDER, true, true},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_SELECTOR]
                      = {XTK_CTRL_SELECTOR,         "selector-bar",                   property_sets [XTK_CTRL_SELECTOR],         selector_events,         COUNT_OF(selector_events),         {XTK_ACCESS_ROLE_GROUP, true, true},       NULL, 0u, TREE, TREE},
					  [XTK_CTRL_SELECTORITEM] = {XTK_CTRL_SELECTORITEM,     "selector-bar-item",              property_sets [XTK_CTRL_SELECTORITEM],     selectoritem_events,     COUNT_OF(selectoritem_events),     {XTK_ACCESS_ROLE_LIST_ITEM, true, true},   NULL, 0u, TREE, TREE},
					  [XTK_CTRL_BREADCRUMB]
                      = {XTK_CTRL_BREADCRUMB,       "breadcrumb-bar",                 property_sets [XTK_CTRL_BREADCRUMB],       breadcrumb_events,       COUNT_OF(breadcrumb_events),       {XTK_ACCESS_ROLE_GROUP, true, true},       NULL, 0u, TREE, TREE},
					  [XTK_CTRL_CRUMB]
                      = {XTK_CTRL_CRUMB,            "breadcrumb-item",                property_sets [XTK_CTRL_CRUMB],            crumb_events,            COUNT_OF(crumb_events),            {XTK_ACCESS_ROLE_LIST_ITEM, true, true},   NULL, 0u, TREE, TREE},
					  [XTK_CTRL_TEACHTIP]
                      = {XTK_CTRL_TEACHTIP,         "teaching-tip",                   property_sets [XTK_CTRL_TEACHTIP],         teachtip_events,         COUNT_OF(teachtip_events),         {XTK_ACCESS_ROLE_GROUP, true, true},       NULL, 0u, TREE, TREE},
					  [XTK_CTRL_TREE]
                      = {XTK_CTRL_TREE,             "tree-view",                      property_sets [XTK_CTRL_TREE],             tree_events,             COUNT_OF(tree_events),             {XTK_ACCESS_ROLE_LIST, true, true},        NULL, 0u, TREE, TREE},
					  [XTK_CTRL_TREEITEM]
                      = {XTK_CTRL_TREEITEM,         "tree-item",                      property_sets [XTK_CTRL_TREEITEM],         treeitem_events,         COUNT_OF(treeitem_events),         {XTK_ACCESS_ROLE_LIST_ITEM, true, true},   NULL, 0u, TREE, TREE},
					  [XTK_CTRL_REFRESH]
                      = {XTK_CTRL_REFRESH,          "refresh",                        property_sets [XTK_CTRL_REFRESH],          refresh_events,          COUNT_OF(refresh_events),          {XTK_ACCESS_ROLE_GROUP, true, true},       NULL, 0u, TREE, TREE},
					  [XTK_CTRL_AVATAR]
                      = {XTK_CTRL_AVATAR,           "person-picture",                 property_sets [XTK_CTRL_AVATAR],           avatar_events,           COUNT_OF(avatar_events),           {XTK_ACCESS_ROLE_IMAGE, false, false},     NULL, 0u, TREE, TREE},
					  [XTK_CTRL_PAGER]
                      = {XTK_CTRL_PAGER,            "pager",                          property_sets [XTK_CTRL_PAGER],            pager_events,            COUNT_OF(pager_events),            {XTK_ACCESS_ROLE_GROUP, true, true},       NULL, 0u, TREE, TREE},
					  [XTK_CTRL_SPLITVIEW]
                      = {XTK_CTRL_SPLITVIEW,        "split-view",                     property_sets [XTK_CTRL_SPLITVIEW],        splitview_events,        COUNT_OF(splitview_events),        {XTK_ACCESS_ROLE_GROUP, false, false},     NULL, 0u, TREE, TREE},
					  [XTK_CTRL_SPLITPANE]
                      = {XTK_CTRL_SPLITPANE,        "split-view-pane",                property_sets [XTK_CTRL_SPLITPANE],        splitpane_events,        COUNT_OF(splitpane_events),        {XTK_ACCESS_ROLE_GROUP, false, false},     NULL, 0u, TREE, TREE},
					  [XTK_CTRL_SPLITBODY]
                      = {XTK_CTRL_SPLITBODY,        "split-view-content",             property_sets [XTK_CTRL_SPLITBODY],        splitbody_events,        COUNT_OF(splitbody_events),        {XTK_ACCESS_ROLE_GROUP, false, false},     NULL, 0u, TREE, TREE},
					  [XTK_CTRL_TITLEBAR]
                      = {XTK_CTRL_TITLEBAR,         "title-bar",                      property_sets [XTK_CTRL_TITLEBAR],         titlebar_events,         COUNT_OF(titlebar_events),         {XTK_ACCESS_ROLE_GROUP, true, true},       NULL, 0u, TREE, TREE},
					  [XTK_CTRL_SCROLLBAR]
                      = {XTK_CTRL_SCROLLBAR,        "scroll-bar",                     property_sets [XTK_CTRL_SCROLLBAR],        scrollbar_events,        COUNT_OF(scrollbar_events),        {XTK_ACCESS_ROLE_SCROLLBAR, false, false}, NULL, 0u, TREE, TREE},
					  [XTK_CTRL_LOOPING]
                      = {XTK_CTRL_LOOPING,          "looping-selector",               property_sets [XTK_CTRL_LOOPING],          looping_events,          COUNT_OF(looping_events),          {XTK_ACCESS_ROLE_LIST, true, true},        NULL, 0u, TREE, TREE},
					  [XTK_CTRL_LOOPITEM]
                      = {XTK_CTRL_LOOPITEM,         "looping-selector-item",          property_sets [XTK_CTRL_LOOPITEM],         NULL,                    0u,                                {XTK_ACCESS_ROLE_LIST_ITEM, false, false}, NULL, 0u, TREE, TREE},
					  [XTK_CTRL_DATEPICKER]
                      = {XTK_CTRL_DATEPICKER,       "date-picker",                    property_sets [XTK_CTRL_DATEPICKER],       datepicker_events,       COUNT_OF(datepicker_events),       {XTK_ACCESS_ROLE_BUTTON, true, true},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_TIMEPICKER]
                      = {XTK_CTRL_TIMEPICKER,       "time-picker",                    property_sets [XTK_CTRL_TIMEPICKER],       timepicker_events,       COUNT_OF(timepicker_events),       {XTK_ACCESS_ROLE_BUTTON, true, true},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_PICKERFLYOUT] = {XTK_CTRL_PICKERFLYOUT,     "picker-flyout",                  property_sets [XTK_CTRL_PICKERFLYOUT],     NULL,                    0u,                                {XTK_ACCESS_ROLE_GROUP, false, false},     NULL, 0u, TREE, TREE},
					  [XTK_CTRL_CALENDAR]
                      = {XTK_CTRL_CALENDAR,         "calendar-view",                  property_sets [XTK_CTRL_CALENDAR],         calendar_events,         COUNT_OF(calendar_events),         {XTK_ACCESS_ROLE_LIST, true, true},        NULL, 0u, TREE, TREE},
					  [XTK_CTRL_CALDAY]
                      = {XTK_CTRL_CALDAY,           "calendar-view-day-item",         property_sets [XTK_CTRL_CALDAY],           NULL,                    0u,                                {XTK_ACCESS_ROLE_LIST_ITEM, false, false}, NULL, 0u, TREE, TREE},
					  [XTK_CTRL_COLORPICKER]
                      = {XTK_CTRL_COLORPICKER,      "color-picker",                   property_sets [XTK_CTRL_COLORPICKER],      colorpicker_events,      COUNT_OF(colorpicker_events),      {XTK_ACCESS_ROLE_GROUP, false, false},     NULL, 0u, TREE, TREE},
					  [XTK_CTRL_COLORSPECTRUM]
                      = {XTK_CTRL_COLORSPECTRUM,    "color-spectrum",                 property_sets [XTK_CTRL_COLORSPECTRUM],    NULL,                    0u,                                {XTK_ACCESS_ROLE_SLIDER, true, true},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_COLORSLIDER]
                      = {XTK_CTRL_COLORSLIDER,      "color-picker-slider",            property_sets [XTK_CTRL_COLORSLIDER],      NULL,                    0u,                                {XTK_ACCESS_ROLE_SLIDER, true, true},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_COLHEADER]
                      = {XTK_CTRL_COLHEADER,        "column-header",                  property_sets [XTK_CTRL_COLHEADER],        colheader_events,        COUNT_OF(colheader_events),        {XTK_ACCESS_ROLE_GROUP, false, false},     NULL, 0u, TREE, TREE},
					  [XTK_CTRL_COLITEM] = {XTK_CTRL_COLITEM,          "column-header-item",             property_sets [XTK_CTRL_COLITEM],          colitem_events,          COUNT_OF(colitem_events),          {XTK_ACCESS_ROLE_BUTTON, true, true},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_COMMANDBAR]
                      = {XTK_CTRL_COMMANDBAR,       "command-bar",                    property_sets [XTK_CTRL_COMMANDBAR],       commandbar_events,       COUNT_OF(commandbar_events),       {XTK_ACCESS_ROLE_GROUP, false, false},     NULL, 0u, TREE, TREE},
					  [XTK_CTRL_APPBARBUTTON]
                      = {XTK_CTRL_APPBARBUTTON,     "app-bar-button",                 property_sets [XTK_CTRL_APPBARBUTTON],     appbarbutton_events,     COUNT_OF(appbarbutton_events),     {XTK_ACCESS_ROLE_BUTTON, true, true},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_APPBARTOGGLE] = {XTK_CTRL_APPBARTOGGLE,     "app-bar-toggle-button",          property_sets [XTK_CTRL_APPBARTOGGLE],     appbartoggle_events,     COUNT_OF(appbartoggle_events),     {XTK_ACCESS_ROLE_CHECKBOX, true, true},    NULL, 0u, TREE, TREE},
					  [XTK_CTRL_APPBARSEP]
                      = {XTK_CTRL_APPBARSEP,        "app-bar-separator",              property_sets [XTK_CTRL_APPBARSEP],        appbarsep_events,        COUNT_OF(appbarsep_events),        {XTK_ACCESS_ROLE_NONE, false, false},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_APPBARELEMENT]
                      = {XTK_CTRL_APPBARELEMENT,    "app-bar-element-container",      property_sets [XTK_CTRL_APPBARELEMENT],    appbarelement_events,    COUNT_OF(appbarelement_events),    {XTK_ACCESS_ROLE_GROUP, false, false},     NULL, 0u, TREE, TREE},
					  [XTK_CTRL_CMDMORE]
                      = {XTK_CTRL_CMDMORE,          "command-bar-more-button",        property_sets [XTK_CTRL_CMDMORE],          NULL,                    0u,                                {XTK_ACCESS_ROLE_BUTTON, true, true},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_COLBUTTON]
                      = {XTK_CTRL_COLBUTTON,        "column-header-button",           property_sets [XTK_CTRL_COLBUTTON],        NULL,                    0u,                                {XTK_ACCESS_ROLE_NONE, false, false},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_GROUPHEADER]
                      = {XTK_CTRL_GROUPHEADER,      "group-header",                   property_sets [XTK_CTRL_GROUPHEADER],      groupheader_events,      COUNT_OF(groupheader_events),      {XTK_ACCESS_ROLE_GROUP, true, true},       NULL, 0u, TREE, TREE},
					  [XTK_CTRL_COMBOITEM]
                      = {XTK_CTRL_COMBOITEM,        "combo-box-item",                 property_sets [XTK_CTRL_COMBOITEM],        NULL,                    0u,                                {XTK_ACCESS_ROLE_LIST_ITEM, false, false}, NULL, 0u, TREE, TREE},
					  [XTK_CTRL_SUGGESTITEM]
                      = {XTK_CTRL_SUGGESTITEM,      "auto-suggest-box-item",          property_sets [XTK_CTRL_SUGGESTITEM],      NULL,                    0u,                                {XTK_ACCESS_ROLE_LIST_ITEM, false, false}, NULL, 0u, TREE, TREE},
					  [XTK_CTRL_MENUPRESENTER]
                      = {XTK_CTRL_MENUPRESENTER,    "menu-flyout-presenter",          property_sets [XTK_CTRL_MENUPRESENTER],    NULL,                    0u,                                {XTK_ACCESS_ROLE_LIST_ITEM, false, false}, NULL, 0u, TREE, TREE},
					  [XTK_CTRL_MENUROW]
                      = {XTK_CTRL_MENUROW,          "menu-flyout-item",               property_sets [XTK_CTRL_MENUROW],          NULL,                    0u,                                {XTK_ACCESS_ROLE_LIST_ITEM, false, false}, NULL, 0u, TREE, TREE},
					  [XTK_CTRL_CMDOVF]
                      = {XTK_CTRL_CMDOVF,           "command-bar-overflow-presenter", property_sets [XTK_CTRL_CMDOVF],           NULL,                    0u,                                {XTK_ACCESS_ROLE_LIST_ITEM, false, false}, NULL, 0u, TREE, TREE},
					  [XTK_CTRL_CMDOVFROW]
                      = {XTK_CTRL_CMDOVFROW,        "command-bar-overflow-item",      property_sets [XTK_CTRL_CMDOVFROW],        NULL,                    0u,                                {XTK_ACCESS_ROLE_LIST_ITEM, false, false}, NULL, 0u, TREE, TREE},
					  [XTK_CTRL_NAVSLOT]
                      = {XTK_CTRL_NAVSLOT,          "nav-slot",                       property_sets [XTK_CTRL_NAVSLOT],          navslot_events,          COUNT_OF(navslot_events),          {XTK_ACCESS_ROLE_GROUP, false, false},     NULL, 0u, TREE, TREE},
					  [XTK_CTRL_FRAME]
                      = {XTK_CTRL_FRAME,            "frame",                          property_sets [XTK_CTRL_FRAME],            frame_events,            COUNT_OF(frame_events),            {XTK_ACCESS_ROLE_GROUP, false, false},     NULL, 0u, TREE, TREE},
					  [XTK_CTRL_FONTICON] = {XTK_CTRL_FONTICON,         "font-icon",                      property_sets [XTK_CTRL_FONTICON],         fonticon_events,         COUNT_OF(fonticon_events),         {XTK_ACCESS_ROLE_NONE, false, false},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_RECTANGLE]
                      = {XTK_CTRL_RECTANGLE,        "rectangle",                      property_sets [XTK_CTRL_RECTANGLE],        rectangle_events,        COUNT_OF(rectangle_events),        {XTK_ACCESS_ROLE_NONE, false, false},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_ELLIPSE]
                      = {XTK_CTRL_ELLIPSE,          "ellipse",                        property_sets [XTK_CTRL_ELLIPSE],          ellipse_events,          COUNT_OF(ellipse_events),          {XTK_ACCESS_ROLE_NONE, false, false},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_LINE]
                      = {XTK_CTRL_LINE,             "line",                           property_sets [XTK_CTRL_LINE],             line_events,             COUNT_OF(line_events),             {XTK_ACCESS_ROLE_NONE, false, false},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_POLYLINE]
                      = {XTK_CTRL_POLYLINE,         "polyline",                       property_sets [XTK_CTRL_POLYLINE],         polyline_events,         COUNT_OF(polyline_events),         {XTK_ACCESS_ROLE_NONE, false, false},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_POLYGON]
                      = {XTK_CTRL_POLYGON,          "polygon",                        property_sets [XTK_CTRL_POLYGON],          polygon_events,          COUNT_OF(polygon_events),          {XTK_ACCESS_ROLE_NONE, false, false},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_PATH]
                      = {XTK_CTRL_PATH,             "path",                           property_sets [XTK_CTRL_PATH],             path_events,             COUNT_OF(path_events),             {XTK_ACCESS_ROLE_NONE, false, false},      NULL, 0u, TREE, TREE},
					  [XTK_CTRL_SEGMENTED] = {XTK_CTRL_SEGMENTED,        "segmented",                      property_sets [XTK_CTRL_SEGMENTED],        segmented_events,        COUNT_OF(segmented_events),        {XTK_ACCESS_ROLE_LIST, true, true},        NULL, 0u, TREE, TREE},
					  [XTK_CTRL_SEGITEM]
                      = {XTK_CTRL_SEGITEM,          "segmented-item",                 property_sets [XTK_CTRL_SEGITEM],          segitem_events,          COUNT_OF(segitem_events),          {XTK_ACCESS_ROLE_LIST_ITEM, true, true},   NULL, 0u, TREE, TREE},
					  [XTK_CTRL_SETTINGSCARD]
                      = {XTK_CTRL_SETTINGSCARD,     "settings-card",                  property_sets [XTK_CTRL_SETTINGSCARD],     settingscard_events,     COUNT_OF(settingscard_events),     {XTK_ACCESS_ROLE_GROUP, true, true},       NULL, 0u, TREE, TREE},
					  [XTK_CTRL_SETTINGSEXPANDER]
                      = {XTK_CTRL_SETTINGSEXPANDER, "settings-expander",              property_sets [XTK_CTRL_SETTINGSEXPANDER], settingsexpander_events, COUNT_OF(settingsexpander_events), {XTK_ACCESS_ROLE_GROUP, true, true},       NULL, 0u, TREE, TREE},
					  [XTK_CTRL_SETTINGSPART] = {XTK_CTRL_SETTINGSPART,     "settings-part",                  property_sets [XTK_CTRL_SETTINGSPART],     NULL,                    0u,                                {XTK_ACCESS_ROLE_TEXT, false, false},      NULL, 0u, TREE, TREE},
};

static bool const default_tabstops [XTK_CTRL_TYPE_COUNT] = {
  [XTK_CTRL_BUTTON]       = true,
  [XTK_CTRL_TOGGLE]       = true,
  [XTK_CTRL_CHECKBOX]     = true,
  [XTK_CTRL_RADIO]        = true,
  [XTK_CTRL_SWITCH]       = true,
  [XTK_CTRL_SLIDER]       = true,
  [XTK_CTRL_TEXTBOX]      = true,
  [XTK_CTRL_LIST]         = true,
  [XTK_CTRL_PASSWORD]     = true,
  [XTK_CTRL_NUMBER]       = true,
  [XTK_CTRL_LINK]         = true,
  [XTK_CTRL_REPEAT]       = true,
  [XTK_CTRL_DROPDOWN]     = true,
  [XTK_CTRL_SPLIT]        = true,
  [XTK_CTRL_COMBO]        = true,
  [XTK_CTRL_EXPANDER]     = true,
  [XTK_CTRL_EXPHEAD]      = true,
  [XTK_CTRL_MENUITEM]     = true,
  [XTK_CTRL_NAVITEM]      = true,
  [XTK_CTRL_TABITEM]      = true,
  [XTK_CTRL_LISTITEM]     = true,
  [XTK_CTRL_LISTBOX]      = true,
  [XTK_CTRL_GRIDVIEW]     = true,
  [XTK_CTRL_ITEMSVIEW]    = true,
  [XTK_CTRL_FLIP]         = true,
  [XTK_CTRL_PIPS]         = true,
  [XTK_CTRL_SUGGEST]      = true,
  [XTK_CTRL_TOGGLESPLIT]  = true,
  [XTK_CTRL_RATING]       = true,
  [XTK_CTRL_SELECTORITEM] = true,
  [XTK_CTRL_CRUMB]        = true,
  [XTK_CTRL_TREE]         = true,
  [XTK_CTRL_TREEITEM]     = true,
  [XTK_CTRL_DATEPICKER]   = true,
  [XTK_CTRL_TIMEPICKER]   = true,
  [XTK_CTRL_CALENDAR]     = true,
  [XTK_CTRL_COLITEM]      = true,
  [XTK_CTRL_APPBARBUTTON] = true,
  [XTK_CTRL_APPBARTOGGLE] = true,
  [XTK_CTRL_SEGITEM]      = true,
};

static bool id_in(uint32_t id, uint32_t const *ids, uint32_t count) {
	for (uint32_t i = 0; i < count; i++)
		if (ids [i] == id) return true;
	return false;
}

bool xtk_catalog_standard(XtkCtrlId id) { return id > XTK_CTRL_ID_INVALID && id < ( XtkCtrlId ) XTK_CTRL_TYPE_COUNT; }

bool xtk_catalog_tabstop(XtkCtrlId id) { return xtk_catalog_standard(id) && default_tabstops [id]; }

XtkCtrlDesc const *xtk_catalog_control(XtkCtrlId id) { return xtk_catalog_standard(id) ? &controls [id] : NULL; }

XtkPropDesc const *xtk_catalog_property(XtkPropertyId id) {
	if (id == XTK_PROP_ID_INVALID || id >= ( XtkPropertyId ) XTK_PROP_STANDARD_COUNT) return NULL;
	return &properties [id];
}

XtkEventDesc const *xtk_catalog_event(XtkEventId id) {
	if (id == XTK_EVENT_ID_INVALID || id >= ( XtkEventId ) XTK_EVENT_STANDARD_COUNT) return NULL;
	return &events [id];
}

XtkPropDesc const *xtk_catalog_ctrlprop(XtkCtrlId control, XtkPropertyId property) {
	XtkCtrlDesc const *desc = xtk_catalog_control(control);
	if (!desc || !xtk_propset_has(desc->properties, property)) return NULL;
	return xtk_catalog_property(property);
}

XtkEventDesc const *xtk_catalog_ctrlevent(XtkCtrlId control, XtkEventId event) {
	XtkCtrlDesc const *desc = xtk_catalog_control(control);
	if (!desc || !id_in(event, desc->events, desc->event_count)) return NULL;
	return xtk_catalog_event(event);
}

uint32_t xtk_catalog_mirrors(XtkCtrlId control, XtkEventId event, XtkPropertyId *out) {
	if (event == XTK_EVENT_ID_INVALID || event >= ( XtkEventId ) XTK_EVENT_STANDARD_COUNT) return 0u;
	uint32_t kept = 0u;
	for (uint32_t i = 0; i < XTK_MIRROR_CANDIDATES && kept < XTK_MIRROR_MAX; i++) {
		XtkPropertyId id = mirrors [event][i];
		if (id != XTK_PROP_INVALID && xtk_catalog_ctrlprop(control, id)) out [kept++] = id;
	}
	return kept;
}

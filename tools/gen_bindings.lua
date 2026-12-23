local catalog = import("catalog", {rootdir = os.scriptdir()}).get()

local function join(lines) return table.concat(lines, "\n") end

local function add(lines, ...)
  for _, line in ipairs({...}) do lines[#lines + 1] = line end
end

local function supports_prop(control, prop) return not prop[4] or prop[4] == control.token end

local function camel(token)
  return (token:gsub("^%l", string.upper):gsub("_(%l)", string.upper))
end

local bindings = catalog.bindings

local function is_a11y(prop) return prop[2]:find("^" .. bindings.a11y_prefix) ~= nil end

local function bind_name(prop)
  if is_a11y(prop) then return (prop[1]:gsub("^a", "")) end
  return bindings.names[prop[2]] or prop[1]
end

local function control_name(control)
  if control.alias then return control.alias end
  if control.stack then return control.stack.name end
  return bindings.controls[control.token] or control.token
end

local parent_set = {}
for _, token in ipairs(bindings.parents) do parent_set[token] = true end

local function is_parent(control) return parent_set[control.token] == true end

local modeled_extra = { XTK_PROP_ITEMS = true, XTK_PROP_GROUPS = true, XTK_PROP_NAV_MODEL = true }

local group_names = {}
for name in pairs(catalog.props) do group_names[#group_names + 1] = name end
table.sort(group_names)

local function find_prop(id)
  for _, name in ipairs(group_names) do
    for _, prop in ipairs(catalog.props[name]) do
      if prop[2] == id and not prop[4] then return prop end
    end
  end
  return nil
end

local function all_props(control)
  local out, seen = {}, {}
  if control.group then
    for _, prop in ipairs(catalog.props[control.group]) do
      if supports_prop(control, prop) then
        out[#out + 1] = prop
        seen[prop[2]] = true
      end
    end
  end
  local override = bindings.extra_props[control.token] or {}
  for _, id in ipairs(control.extra or {}) do
    local prop = nil
    for _, spec in ipairs(override) do
      if spec[2] == id then prop = spec end
    end
    prop = prop or (not modeled_extra[id] and not seen[id] and find_prop(id))
    if prop then out[#out + 1] = prop end
  end
  local names = {}
  for _, prop in ipairs(out) do names[prop[1]] = true end
  for _, spec in ipairs(override) do
    if not names[spec[1]] then out[#out + 1] = spec end
  end
  return out
end

local function plain_props(control)
  local out = {}
  local primary = bindings.primary[control.token]
  for _, prop in ipairs(all_props(control)) do
    if not is_a11y(prop) and prop[2] ~= primary then out[#out + 1] = prop end
  end
  return out
end

local function primary_prop(control)
  if control.no_primary then return nil end
  local id = bindings.primary[control.token]
  if not id then return nil end
  for _, prop in ipairs(all_props(control)) do
    if prop[2] == id then return prop end
  end
  error(control.token .. ": primary property " .. id .. " not supported")
end

local function has_a11y(control)
  for _, prop in ipairs(all_props(control)) do
    if is_a11y(prop) then return true end
  end
  return false
end

local function a11y_props()
  local out = {}
  for _, prop in ipairs(catalog.props.layout) do
    if is_a11y(prop) then out[#out + 1] = prop end
  end
  return out
end

local function prop_by_id(control, id)
  for _, prop in ipairs(all_props(control)) do
    if prop[2] == id then return prop end
  end
  return nil
end

local function covers(control, ids)
  for _, id in ipairs(ids) do
    if not prop_by_id(control, id) then return false end
  end
  return true
end

local function shorthands(control)
  local out = {}
  for _, s in ipairs(bindings.shorthands) do
    if covers(control, s.props) then out[#out + 1] = s end
  end
  return out
end

local function quads(control)
  local out = {}
  for _, q in ipairs(bindings.quads) do
    if covers(control, q.props) then out[#out + 1] = q end
  end
  return out
end

local function find_control(token)
  for _, control in ipairs(catalog.public) do
    if control.token == token then return control end
  end
  error("unknown control " .. token)
end

local function stack_controls()
  local out = {}
  for _, s in ipairs(bindings.stacks) do
    local base = find_control(s.base)
    local copy = {}
    for k, v in pairs(base) do copy[k] = v end
    copy.stack = s
    copy.base_token = base.token
    out[#out + 1] = copy
  end
  return out
end

local function presets(control)
  local out = {}
  for _, p in ipairs(bindings.presets[control_name(control)] or {}) do
    out[#out + 1] = {name = p[1], id = p[2], kind = p[3], value = p[4]}
  end
  return out
end

local function icon_controls()
  local out = {}
  for _, token in ipairs(bindings.icon_variants) do
    local copy = {}
    for k, v in pairs(find_control(token)) do copy[k] = v end
    copy.alias = "icon" .. token
    copy.base_token = token
    copy.no_primary = true
    out[#out + 1] = copy
  end
  return out
end

local function hidden_by_stack(control, prop)
  return control.stack ~= nil and prop[2] == control.stack.prop
end

local invoke_i32 = { list = true, listbox = true, gridview = true, itemsview = true, tree = true }

local function control_events(control)
  local out = {}
  for _, key in ipairs(control.events) do
    local def = catalog.events[key]
    if key == "realize" and control.token == "calendar" then
      def = {key = key, id = def.id, token = "onvisiblerange", payload = "date_range"}
    end
    if def.payload ~= "window" then
      if key == "invoke" and invoke_i32[control.token] then
        local copy = {}
        for k, v in pairs(def) do copy[k] = v end
        copy.payload = "i32"
        def = copy
      end
      if key == "select" and control.token == "breadcrumb" then
        local copy = {}
        for k, v in pairs(def) do copy[k] = v end
        copy.token = "onclick"
        def = copy
      end
      out[#out + 1] = def
    end
  end
  return out
end

local function virtualized(control)
  if control.token == "calendar" then return false end
  for _, key in ipairs(control.events) do
    if key == "realize" then return true end
  end
  return false
end

local function binding_controls()
  local out = {}
  for _, control in ipairs(catalog.public) do out[#out + 1] = control end
  for _, control in ipairs(stack_controls()) do out[#out + 1] = control end
  for _, control in ipairs(icon_controls()) do out[#out + 1] = control end
  return out
end

local function visible_props(control)
  local out = {}
  for _, prop in ipairs(plain_props(control)) do
    if not hidden_by_stack(control, prop) then out[#out + 1] = prop end
  end
  return out
end

local rust_keywords = {
  ["self"] = true, ["type"] = true, ["loop"] = true, ["move"] = true, ["ref"] = true, ["match"] = true,
  ["mod"] = true, ["use"] = true, ["fn"] = true, ["impl"] = true, ["box"] = true, ["final"] = true,
}

local function rust_ident(name)
  return rust_keywords[name] and (name .. "_") or name
end

local rust_value = {
  bool = {"bool", "self.0.prop(sys::%s, Val::Bool(v));"},
  i32 = {"i32", "self.0.prop(sys::%s, Val::I32(v));"},
  f32 = {"impl Num", "self.0.prop(sys::%s, Val::F32(v.f32()));"},
  f64 = {"impl Num", "self.0.prop(sys::%s, Val::F64(v.f64()));"},
  color = {"u32", "self.0.prop(sys::%s, Val::Color(v));"},
  string = {"impl AsRef<str>", "self.0.text(sys::%s, v.as_ref());"},
  resource = {"u64", "self.0.prop(sys::%s, Val::Resource(v));"},
  bytes = {"&[u8]", "self.0.arena().set_bytes(self.0.id, sys::%s, v);"},
  selranges = {"&[SelRange]", "self.0.arena().set_selranges(self.0.id, sys::%s, v);"},
  grad = {"LinearGrad", "self.0.arena().set_grad(self.0.id, sys::%s, v);"},
  f32s = {"&[f32]", "self.0.arena().set_f32s(self.0.id, sys::%s, v);"},
  points = {"&[(f32, f32)]", "self.0.arena().set_points(self.0.id, sys::%s, v);"},
  dates = {"&[i32]", "self.0.arena().set_i32s(self.0.id, sys::%s, v);"},
  densities = {"&[Density]", "self.0.arena().set_densities(self.0.id, sys::%s, v);"},
}

local rust_owned = {
  bool = {"bool", "Value::Bool(v)"},
  i32 = {"i32", "Value::I32(v)"},
  f32 = {"impl Num", "Value::F32(v.f32())"},
  f64 = {"impl Num", "Value::F64(v.f64())"},
  color = {"u32", "Value::Color(v)"},
  string = {"impl AsRef<str>", "Value::Str(v.as_ref().to_owned())"},
  resource = {"u64", "Value::Resource(v)"},
}

local rust_payload = {
  bool = {"bool", "f(payload::bool_(p))"},
  i32 = {"i32", "f(payload::i32_(p))"},
  f32 = {"f32", "f(payload::f32_(p))"},
  f64 = {"f64", "f(payload::f64_(p))"},
  string = {"String", "f(payload::str_(p))"},
  query = {"String, i32", "{ let (a, b) = payload::query(p); f(a, b) }"},
  rating = {"f64, i32", "{ let (a, b) = payload::rating(p); f(a, b) }"},
  index_bool = {"i32, bool", "{ let (a, b) = payload::index_bool(p); f(a, b) }"},
  range = {"f32, f32", "{ let (a, b) = payload::range(p); f(a, b) }"},
  ranges = {"Vec<SelRange>, i32", "{ let (a, b) = payload::ranges(p); f(a, b) }"},
  scroll = {"ScrollPos", "f(payload::scroll(p))"},
  move = {"i32, i32", "{ let (a, b) = payload::move_(p); f(a, b) }"},
  date_range = {"i32, i32", "{ let (a, b) = payload::window(p); f(a, b) }"},
  key = {"KeyEvent", ""},
}

local function event_method(def)
  return rust_ident((def.token:gsub("^on", "on_")))
end

local function enum_name(c_name) return (c_name:gsub("^Xtk", ""):gsub("^Xent", "")) end

local function variant(member)
  local digits, rest = member:match("^(%d+)(.*)$")
  if digits then member = rest .. digits end
  return (member:lower():gsub("^%l", string.upper):gsub("_(%w)", string.upper))
end

local function sorted_enums()
  local names = {}
  for name in pairs(catalog.enums) do names[#names + 1] = name end
  table.sort(names)
  return names
end

local function rust_enum(c_name)
  local def = catalog.enums[c_name]
  local lines = {
    "#[repr(u32)]",
    "#[derive(Clone, Copy, Debug, PartialEq, Eq, Hash)]",
    "pub enum " .. enum_name(c_name) .. " {",
  }
  for _, member in ipairs(def.members) do
    add(lines, "    " .. variant(member) .. " = sys::" .. def.prefix .. member .. " as u32,")
  end
  add(lines, "}")
  return join(lines)
end

local function rust_method(lines, name, params, body, where)
  add(lines, "    pub fn " .. name .. "(self" .. (params ~= "" and (", " .. params) or "") .. ") -> Self" .. (where or "") .. " {",
    "        " .. body, "        self", "    }")
end

local function rust_prop(lines, prop)
  local name = rust_ident(bind_name(prop))
  if prop.values then
    rust_method(lines, name, "v: " .. enum_name(prop.values), "self.0.prop(sys::" .. prop[2] .. ", Val::Enum(v as u32));")
    return
  end
  local spec = assert(rust_value[prop[3]], prop[3])
  rust_method(lines, name, "v: " .. spec[1], string.format(spec[2], prop[2]))
end

local function rust_event(lines, def)
  if def.payload == "window" then return end
  if def.payload == "key" then
    rust_method(lines, event_method(def), "f: impl Fn(KeyEvent) -> Option<M> + 'static",
      "self.0.on_key(sys::" .. def.id .. ", f);")
    return
  end
  local payload = rust_payload[def.payload]
  if not payload then
    rust_method(lines, event_method(def), "msg: M", "self.0.on_value(sys::" .. def.id .. ", msg);", " where M: Clone")
    return
  end
  rust_method(lines, event_method(def), "f: impl Fn(" .. payload[1] .. ") -> M + 'static",
    "self.0.on(sys::" .. def.id .. ", move |p| " .. payload[2] .. ");")
end

local rust_models = {
  strings = {{"items<S: AsRef<str>>", "items: impl IntoIterator<Item = S>",
    "self.0.model(|_| Model::Strings(items.into_iter().map(|s| s.as_ref().to_owned()).collect()));"}},
  names = {{"names<S: AsRef<str>>", "names: impl IntoIterator<Item = S>",
    "self.0.model(|_| Model::Strings(names.into_iter().map(|s| s.as_ref().to_owned()).collect()));"}},
  tabs = {{"items<T: Into<TabPage>>", "items: impl IntoIterator<Item = T>",
    "self.0.model(|_| Model::Tabs(items.into_iter().map(Into::into).collect()));"}},
  segmented = {{"items<T: Into<Segment>>", "items: impl IntoIterator<Item = T>",
    "self.0.model(|_| Model::Segments(items.into_iter().map(Into::into).collect()));"}},
  tree = {{"items", "items: &[TreeNode]", "self.0.model(|_| Model::Tree(items.to_vec()));"}},
  selector = {{"items", "items: &[(Option<&str>, &str, bool)]",
    "self.0.model(|_| Model::Selector(items.iter().map(|(i, t, d)| (i.map(str::to_owned), (*t).to_owned(), *d)).collect()));"}},
  nav = {
    {"items<T: Into<NavItem>>", "items: impl IntoIterator<Item = T>",
      "self.0.model(|m| { let (_, b, t) = nav_parts(m); Model::Nav(items.into_iter().map(Into::into).collect(), b, t) });"},
    {"window_titlebar", "v: NavTitleBar", "self.0.model(|m| { let (xs, _, t) = nav_parts(m); Model::Nav(xs, v as u8, t) });"},
    {"app_title", "v: impl AsRef<str>", "self.0.model(|m| { let (xs, b, _) = nav_parts(m); Model::Nav(xs, b, Some(v.as_ref().to_owned())) });"},
  },
}

local rust_menu = {"menu<K: Kids<'ui, M>>", "items: K",
  "let fly = self.0.fresh(sys::XTK_CTRL_MENUFLY, &raw const sys::flux_ctrl_menufly);\n        items.attach(&fly);\n        self.0.kid(fly.id);"}

local rust_extras = {
  radiogroup = {
    {"header", "text: impl AsRef<str>",
      "let t = self.0.fresh(sys::XTK_CTRL_TEXT, &raw const sys::flux_ctrl_text);\n        t.text(sys::XTK_PROP_TEXT, text.as_ref());\n        self.0.kid(t.id);"},
    {"items<S: AsRef<str>>", "items: impl IntoIterator<Item = S>",
      "for label in items {\n            let r = self.0.fresh(sys::XTK_CTRL_RADIO, &raw const sys::flux_ctrl_radio);\n            r.text(sys::XTK_PROP_TEXT, label.as_ref());\n            self.0.kid(r.id);\n        }"},
  },
  dropdown = {rust_menu},
  split = {rust_menu},
  togglesplit = {rust_menu},
  appbarbutton = {rust_menu},
}

local function rust_primary(control)
  local primary = primary_prop(control)
  if not primary then return "", "" end
  return "text: impl AsRef<str>", "        c.0.text(sys::" .. primary[2] .. ", text.as_ref());"
end

local function rust_ctor(control, name)
  local params, set = rust_primary(control)
  local token = control.base_token or control.token
  local lines = {
    "impl<'ui, M: 'static> Ui<'ui, M> {",
    "    pub fn " .. rust_ident(control_name(control)) .. "(&self" .. (params ~= "" and (", " .. params) or "") .. ") -> "
      .. name .. "<'ui, M> {",
    "        let c = " .. name .. "(self.el(sys::XTK_CTRL_" .. token:upper() .. ", &raw const sys::flux_ctrl_" .. token .. "));",
  }
  if set ~= "" then add(lines, set) end
  if control.stack then add(lines, "        c.0.prop(sys::" .. control.stack.prop .. ", Val::Enum(sys::" .. control.stack.value .. " as u32));") end
  for _, p in ipairs(presets(control)) do
    local v = p.kind == "bool" and ("Val::Bool(" .. p.value .. ")") or ("Val::Enum(sys::" .. p.value .. " as u32)")
    add(lines, "        c.0.prop(sys::" .. p.id .. ", " .. v .. ");")
  end
  add(lines, "        c", "    }", "}")
  return join(lines)
end

local function rust_control(control)
  local name = camel(control.token)
  local lines = {
    "pub struct " .. name .. "<'ui, M: 'static>(pub(crate) El<'ui, M>);",
    "",
    rust_ctor(control, name),
    "",
    "impl<'ui, M: 'static> " .. name .. "<'ui, M> {",
  }
  rust_method(lines, "key", "key: impl Hash", "self.0.key(crate::ui::hash(key));")
  rust_method(lines, "focus", "token: impl Hash", "self.0.focus(crate::ui::hash(token));")
  rust_method(lines, "child", "kids: impl Kids<'ui, M>", "kids.attach(&self.0);")
  rust_method(lines, "children", "kids: impl Kids<'ui, M>", "kids.attach(&self.0);")
  rust_method(lines, "context_menu<K: Kids<'ui, M>>", "items: K", "self.0.push_context_menu(items);")
  rust_method(lines, "popup", "popup: impl Kids<'ui, M>", "popup.attach(&self.0);")
  add(lines,
    "    pub fn extend<K: Kids<'ui, M>>(self, kids: impl IntoIterator<Item = K>) -> Self {",
    "        for kid in kids {",
    "            kid.attach(&self.0);",
    "        }",
    "        self",
    "    }")
  for _, prop in ipairs(plain_props(control)) do rust_prop(lines, prop) end
  for _, s in ipairs(shorthands(control)) do
    local sets = {}
    for _, id in ipairs(s.props) do sets[#sets + 1] = "self.0.prop(sys::" .. id .. ", Val::F32(v.f32()));" end
    rust_method(lines, s.name, "v: impl Num", table.concat(sets, "\n        "))
  end
  for _, q in ipairs(quads(control)) do
    local sets = {}
    for i, id in ipairs(q.props) do sets[#sets + 1] = "self.0.prop(sys::" .. id .. ", Val::F32(" .. ({"l", "t", "r", "b"})[i] .. ".f32()));" end
    rust_method(lines, q.name, "l: impl Num, t: impl Num, r: impl Num, b: impl Num", table.concat(sets, "\n        "))
  end
  if has_a11y(control) then rust_method(lines, "a11y", "a11y: A11y", "self.0.a11y(a11y);") end
  for _, def in ipairs(control_events(control)) do rust_event(lines, def) end
  if virtualized(control) then
    if control.token == "tree" then
      add(lines,
        "    pub fn item<E: Into<El<'ui, M>>>(self, item: impl Fn(&Ui<'ui, M>, usize) -> E + 'ui) -> Self {",
        "        self.0.items(0, move |ui, i| item(ui, i).into());",
        "        self",
        "    }")
    else
      add(lines,
        "    pub fn items<E: Into<El<'ui, M>>>(self, count: usize, item: impl Fn(&Ui<'ui, M>, usize) -> E + 'ui) -> Self {",
        "        self.0.items(count, move |ui, i| item(ui, i).into());",
        "        self",
        "    }",
        "    pub fn groups<E: Into<El<'ui, M>>>(self, counts: &[i32], header: impl Fn(&Ui<'ui, M>, usize) -> E + 'ui) -> Self {",
        "        self.0.groups(counts, move |ui, g| header(ui, g).into());",
        "        self",
        "    }")
    end
  end
  for _, m in ipairs(rust_models[control.model] or {}) do
    add(lines, "    pub fn " .. m[1] .. "(self, " .. m[2] .. ") -> Self {", "        " .. m[3], "        self", "    }")
  end
  for _, m in ipairs(rust_extras[control.token] or {}) do
    add(lines, "    pub fn " .. m[1] .. "(self, " .. m[2] .. ") -> Self {", "        " .. m[3], "        self", "    }")
  end
  add(lines,
    "}",
    "",
    "impl<'ui, M: 'static> From<" .. name .. "<'ui, M>> for El<'ui, M> {",
    "    fn from(c: " .. name .. "<'ui, M>) -> Self {",
    "        c.0",
    "    }",
    "}",
    "",
    "impl<'ui, M: 'static> Kids<'ui, M> for " .. name .. "<'ui, M> {",
    "    fn attach(self, parent: &El<'ui, M>) {",
    "        parent.kid(self.0.id);",
    "    }",
    "}")
  return join(lines)
end

local function rust_a11y()
  local lines = {"impl A11y {"}
  for _, prop in ipairs(a11y_props()) do
    local name = rust_ident(bind_name(prop))
    if prop.values then
      add(lines, "    pub fn " .. name .. "(self, v: " .. enum_name(prop.values) .. ") -> Self {",
        "        self.with(sys::" .. prop[2] .. ", Value::Enum(v as u32))", "    }")
    else
      local spec = rust_owned[prop[3]]
      add(lines, "    pub fn " .. name .. "(self, v: " .. spec[1] .. ") -> Self {",
        "        self.with(sys::" .. prop[2] .. ", " .. spec[2] .. ")", "    }")
    end
  end
  add(lines, "}")
  return join(lines)
end

local function rust()
  local chunks = {
    "#![allow(clippy::unnecessary_cast)]",
    "",
    "use crate::ui::{Model, Val, payload};",
    "use crate::{A11y, Density, El, KeyEvent, Kids, LinearGrad, NavItem, Num, ScrollPos, Segment, SelRange, TabPage, TreeNode, Ui, Value};",
    "use core::hash::Hash;",
    "use oxent_sys as sys;",
    "",
    "fn nav_parts(m: Option<Box<Model>>) -> (Vec<NavItem>, u8, Option<String>) {",
    "    match m.map(|b| *b) {",
    "        Some(Model::Nav(xs, b, t)) => (xs, b, t),",
    "        _ => (Vec::new(), 0, None),",
    "    }",
    "}",
  }
  for _, name in ipairs(sorted_enums()) do add(chunks, "", rust_enum(name)) end
  add(chunks, "", rust_a11y())
  for _, control in ipairs(catalog.public) do add(chunks, "", rust_control(control)) end
  for _, control in ipairs(stack_controls()) do add(chunks, "", rust_ctor(control, camel(control.base_token))) end
  for _, control in ipairs(icon_controls()) do add(chunks, "", rust_ctor(control, camel(control.base_token))) end
  add(chunks, "", "impl<'ui, M: 'static> Ui<'ui, M> {",
    "    pub fn menusep(&self) -> Menuitem<'ui, M> {",
    "        Menuitem(self.el(sys::XTK_CTRL_MENUITEM, &raw const sys::flux_ctrl_menuitem))",
    "    }",
    "}")
  add(chunks, "")
  return join(chunks)
end

local zig_keywords = {}
for _, word in ipairs({
  "addrspace", "align", "allowzero", "and", "anyframe", "anytype", "asm", "break", "callconv", "catch", "comptime",
  "const", "continue", "defer", "else", "enum", "errdefer", "error", "export", "extern", "fn", "for", "if", "inline",
  "noalias", "nosuspend", "noinline", "opaque", "or", "orelse", "packed", "pub", "resume", "return", "linksection",
  "struct", "suspend", "switch", "test", "threadlocal", "try", "union", "unreachable", "var", "volatile", "while",
}) do zig_keywords[word] = true end

local function zig_ident(name)
  if zig_keywords[name] or not name:match("^[%a_][%w_]*$") then return '@"' .. name .. '"' end
  return name
end

local function zig_field(member)
  local digits, rest = member:match("^(%d+)(.*)$")
  if digits then member = rest .. digits end
  return zig_ident(member:lower())
end

local zig_type = {
  bool = "bool",
  i32 = "i32",
  f32 = "f32",
  f64 = "f64",
  color = "u32",
  string = "[]const u8",
  resource = "u64",
  bytes = "[]const u8",
  selranges = "[]const SelRange",
  grad = "LinearGrad",
  f32s = "[]const f32",
  points = "[]const Point",
  dates = "[]const i32",
  densities = "[]const Density",
}

local zig_pay = {
  none = "none", bool = "bool", i32 = "i32", f32 = "f32", f64 = "f64", string = "str", query = "query",
  rating = "rating", index_bool = "index_bool", range = "range", ranges = "ranges", scroll = "scroll", move = "move", key = "key",
  date_range = "date_range",
}

local zig_models = {
  strings = {{"items", "strings", "[]const u8"}},
  names = {{"names", "strings", "[]const u8"}},
  tabs = {{"items", "tabs", "rt.Tab"}},
  selector = {{"items", "selector", "rt.SelectorItem"}},
  segmented = {{"items", "segments", "rt.Segment"}},
  nav = {{"items", "nav_items", "NavItem"}, {"window_titlebar", "nav_titlebar", "NavTitleBar"}, {"app_title", "nav_title", "[]const u8"}},
  tree = {{"items", "tree", "rt.TreeNode"}},
}

local zig_extras = {
  radiogroup = {{"items", "rt.RadioItems"}, {"header", "rt.RadioHeader"}},
  dropdown = {{"menu", "rt.Menu"}},
  split = {{"menu", "rt.Menu"}},
  togglesplit = {{"menu", "rt.Menu"}},
  appbarbutton = {{"menu", "rt.Menu"}},
}

local function zig_enum(c_name)
  local def = catalog.enums[c_name]
  local lines = {"pub const " .. enum_name(c_name) .. " = enum(c_int) {"}
  for _, member in ipairs(def.members) do
    add(lines, "    " .. zig_field(member) .. " = c." .. def.prefix .. member .. ",")
  end
  add(lines, "};")
  return join(lines)
end

local function zig_prop_type(prop)
  return prop.values and enum_name(prop.values) or assert(zig_type[prop[3]], prop[3])
end

local function zig_decl(lines, name, value)
  add(lines, "        pub const " .. zig_ident(name) .. " = " .. value .. ";")
end

local function zig_ids(ids)
  local out = {}
  for _, id in ipairs(ids) do out[#out + 1] = "c." .. id end
  return ".{ " .. table.concat(out, ", ") .. " }"
end

local function zig_schema(control)
  local lines = {"    pub const " .. zig_ident(control.token) .. " = struct {"}
  zig_decl(lines, "key", "rt.Key")
  zig_decl(lines, "focus", "rt.Focus")
  zig_decl(lines, "children", "rt.Children")
  zig_decl(lines, "context_menu", "rt.Menu")
  zig_decl(lines, "popup", "rt.Children")
  for _, prop in ipairs(plain_props(control)) do
    local pkind = prop[3] == "bytes" and "rt.BytesPropOf(c." .. prop[2] .. ")" or "rt.PropOf(c." .. prop[2] .. ", " .. zig_prop_type(prop) .. ")"
    zig_decl(lines, bind_name(prop), pkind)
  end
  for _, s in ipairs(shorthands(control)) do zig_decl(lines, s.name, "rt.ShortOf(" .. zig_ids(s.props) .. ")") end
  for _, q in ipairs(quads(control)) do zig_decl(lines, q.name, "rt.QuadOf(" .. zig_ids(q.props) .. ")") end
  if has_a11y(control) then zig_decl(lines, "a11y", "rt.A11yOf(A11yFields)") end
  for _, def in ipairs(control_events(control)) do
    if def.payload == "key" then
      zig_decl(lines, (def.token:gsub("^on", "on_")), "rt.KeyEventOf(c." .. def.id .. ", KeyEvent)")
    else
      zig_decl(lines, (def.token:gsub("^on", "on_")), "rt.EventOf(c." .. def.id .. ", ." .. zig_pay[def.payload] .. ")")
    end
  end
  if virtualized(control) then
    zig_decl(lines, control.token == "tree" and "item" or "items", "rt.Virtual")
  end
  for _, p in ipairs(control.extra or {}) do
    if p == "XTK_PROP_GROUPS" then zig_decl(lines, "groups", "rt.Groups") end
  end
  for _, m in ipairs(zig_models[control.model] or {}) do zig_decl(lines, m[1], "rt.ModelOf(." .. m[2] .. ", " .. m[3] .. ")") end
  for _, m in ipairs(zig_extras[control.token] or {}) do zig_decl(lines, m[1], m[2]) end
  add(lines, "    };")
  return join(lines)
end

local function zig_ctor(control)
  local token = control.base_token or control.token
  local primary = primary_prop(control)
  local params = {"ui: anytype"}
  if primary then params[#params + 1] = "label: []const u8" end
  params[#params + 1] = "opts: anytype"
  if is_parent(control) then params[#params + 1] = "children: anytype" end
  local lines = {
    "pub fn " .. zig_ident(control_name(control)) .. "(" .. table.concat(params, ", ") .. ") El {",
    "    const e = rt.build(ui, schema." .. zig_ident(token) .. ", c.XTK_CTRL_" .. token:upper() .. ", &c.flux_ctrl_" .. token .. ", opts);",
  }
  if primary then add(lines, "    rt.primary(ui, e, c." .. primary[2] .. ", label);") end
  if control.stack then
    add(lines, "    rt.enumProp(ui, e, c." .. control.stack.prop .. ", c." .. control.stack.value .. ");")
  end
  for _, p in ipairs(presets(control)) do
    local call = p.kind == "bool" and ("rt.boolProp(ui, e, c." .. p.id .. ", " .. p.value .. ");")
      or ("rt.enumProp(ui, e, c." .. p.id .. ", c." .. p.value .. ");")
    add(lines, "    if (!@hasField(@TypeOf(opts), \"" .. p.name .. "\")) " .. call)
  end
  add(lines, is_parent(control) and "    return rt.kids(ui, e, children);" or "    return e;", "}")
  return join(lines)
end

local function zig()
  local chunks = {
    'pub const c = @import("c");',
    'const rt = @import("runtime.zig");',
    "",
    "pub const Ui = rt.Ui;",
    "pub const El = rt.El;",
    "pub const ScrollPos = rt.ScrollPos;",
    "pub const KeyMod = rt.KeyMod;",
    "pub const KeyEvent = struct {",
    "    code: KeyCode,",
    "    mods: u32,",
    "    pub fn ctrl(self: KeyEvent) bool { return (self.mods & KeyMod.ctrl) != 0; }",
    "    pub fn shift(self: KeyEvent) bool { return (self.mods & KeyMod.shift) != 0; }",
    "    pub fn alt(self: KeyEvent) bool { return (self.mods & KeyMod.alt) != 0; }",
    "    pub fn meta(self: KeyEvent) bool { return (self.mods & KeyMod.meta) != 0; }",
    "    pub fn repeat(self: KeyEvent) bool { return (self.mods & KeyMod.repeat) != 0; }",
    "};",
    "pub const Value = rt.Value;",
    "pub const Theme = rt.Theme;",
    "pub const Backdrop = rt.Backdrop;",
    "pub const Window = rt.Window;",
    "pub const Channel = rt.Channel;",
    "pub const Tab = rt.Tab;",
    "pub const SelectorItem = rt.SelectorItem;",
    "pub const Segment = rt.Segment;",
    "pub const Density = rt.Density;",
    "pub const NavBadge = rt.NavBadge(BadgeMode);",
    "pub const TreeNode = rt.TreeNode;",
    "pub const SelRange = rt.SelRange;",
    "pub const selrangesHas = rt.selrangesHas;",
    "pub const selrangesCount = rt.selrangesCount;",
    "pub const LinearGrad = rt.LinearGrad;",
    "pub const Point = rt.Point;",
    "pub const Dl = rt.Dl;",
    "pub const run = rt.run;",
    "pub const app = rt.app;",
    "pub const map = rt.map;",
    "pub const memo = rt.memo;",
    "pub const static = rt.static;",
    "pub const region = rt.region;",
    "pub const invalidate = rt.invalidate;",
    "pub const currentWindow = rt.currentWindow;",
    "pub const allocator = rt.allocator;",
    "pub const compose = rt.compose;",
    "pub const Str = rt.Str;",
    "pub const Style = rt.Style;",
    "pub const PixelFormat = rt.PixelFormat;",
    "pub const imageSource = rt.imageSource;",
    "pub const imagePixels = rt.imagePixels;",
    "pub const imagePixelsUpdate = rt.imagePixelsUpdate;",
    "pub const imagePixelsFree = rt.imagePixelsFree;",
    "pub const sep = rt.sep;",
    "pub fn menusep(ui: anytype) El {",
    "    return rt.build(ui, schema.menuitem, c.XTK_CTRL_MENUITEM, &c.flux_ctrl_menuitem, .{});",
    "}",
    "pub fn contextMenu(ui: anytype, e: El, items: anytype) El {",
    "    rt.apply(ui, e, rt.Menu, items);",
    "    return e;",
    "}",
    "pub const MotionOpts = rt.MotionOpts;",
    "pub const styled = rt.styled;",
    "pub const motion = rt.motion;",
    "pub const connected = rt.connected;",
    "pub const connectedCoord = rt.connectedCoord;",
    "pub const hot = @import(\"hot.zig\");",
    "",
    "pub const NavItem = struct { kind: NavKind, icon: ?[]const u8 = null, label: ?[]const u8 = null, expanded: bool = false, unrealized: bool = false, badge: ?NavBadge = null };",
    "",
    "pub fn navTransition(prev: anytype, next: anytype, mode: NavPaneMode) NavTransitionKind {",
    "    const r = c.xtk_nav_transition(rt.navIndex(prev), rt.navIndex(next), @intCast(@intFromEnum(mode)));",
    "    return @enumFromInt(@as(c_int, @intCast(r)));",
    "}",
  }
  for _, name in ipairs(sorted_enums()) do add(chunks, "", zig_enum(name)) end
  add(chunks, "", "pub const Key = KeyCode;")
  local a11y = {"pub const A11yFields = struct {"}
  for _, prop in ipairs(a11y_props()) do
    add(a11y, "    pub const " .. zig_ident(bind_name(prop)) .. " = rt.PropOf(c." .. prop[2] .. ", " .. zig_prop_type(prop) .. ");")
  end
  add(a11y, "};")
  add(chunks, "", join(a11y), "", "pub const schema = struct {")
  for _, control in ipairs(catalog.public) do add(chunks, zig_schema(control)) end
  add(chunks, "};")
  for _, control in ipairs(binding_controls()) do add(chunks, "", zig_ctor(control)) end
  add(chunks, "")
  return join(chunks)
end

local py_keywords = {}
for _, word in ipairs({
  "False", "None", "True", "and", "as", "assert", "async", "await", "break", "class", "continue", "def", "del",
  "elif", "else", "except", "finally", "for", "from", "global", "if", "import", "in", "is", "lambda", "nonlocal",
  "not", "or", "pass", "raise", "return", "try", "while", "with", "yield",
}) do py_keywords[word] = true end

local function py_ident(name) return py_keywords[name] and (name .. "_") or name end

local function py_member(member)
  local digits, rest = member:match("^(%d+)(.*)$")
  return digits and (rest .. digits) or member
end

local py_kind = {
  bool = {"K_BOOL", "bool"},
  i32 = {"K_I32", "int"},
  f32 = {"K_F32", "float"},
  f64 = {"K_F64", "float"},
  enum = {"K_ENUM", nil},
  color = {"K_COLOR", "int"},
  string = {"K_STRING", "str"},
  resource = {"K_RESOURCE", "int"},
  bytes = {"K_BYTES", "bytes"},
  selranges = {"K_SELRANGES", "Sequence[SelRange | tuple[int, int]]"},
  grad = {"K_GRAD", "LinearGrad"},
  f32s = {"K_F32S", "Sequence[float]"},
  points = {"K_POINTS", "Sequence[tuple[float, float]]"},
  dates = {"K_DATES", "Sequence[int]"},
  densities = {"K_DENSITIES", "Sequence[tuple[int, Sequence[int]]]"},
}

local py_payload = {
  none = {"P_NONE", "Msg"},
  bool = {"P_BOOL", "Msg | Callable[[bool], Msg]"},
  i32 = {"P_I32", "Msg | Callable[[int], Msg]"},
  f32 = {"P_F32", "Msg | Callable[[float], Msg]"},
  f64 = {"P_F64", "Msg | Callable[[float], Msg]"},
  string = {"P_STRING", "Msg | Callable[[str], Msg]"},
  query = {"P_QUERY", "Msg | Callable[[str, int], Msg]"},
  rating = {"P_RATING", "Msg | Callable[[float, int], Msg]"},
  index_bool = {"P_INDEX_BOOL", "Msg | Callable[[int, bool], Msg]"},
  range = {"P_RANGE", "Msg | Callable[[float, float], Msg]"},
  ranges = {"P_RANGES", "Msg | Callable[[list[SelRange], int], Msg]"},
  scroll = {"P_SCROLL", "Msg | Callable[[ScrollPos], Msg]"},
  move = {"P_MOVE", "Msg | Callable[[int, int], Msg]"},
  date_range = {"P_WINDOW", "Msg | Callable[[int, int], Msg]"},
  key = {"P_KEY", "Msg | Callable[[KeyEvent], Msg | None]"},
}

local function py_event_name(def) return py_ident((def.token:gsub("^on", "on_"))) end

local function py_literal(member) return '"' .. py_member(member):lower() .. '"' end

local function py_prop_entry(prop)
  local enum = prop.values and ("_E_" .. enum_name(prop.values)) or "None"
  return string.format("(%s, %s, %s)", prop[2], py_kind[prop[3]][1], enum)
end

local function py_ids(list)
  local out = {}
  for _, s in ipairs(list) do
    for _, id in ipairs(s.props) do out[#out + 1] = id end
  end
  return out
end

local function cython_ids()
  local lines = {'cdef extern from "xtk/xtk.h":', "    enum:"}
  local seen = {}
  local function declare(name)
    if not seen[name] then
      seen[name] = true
      add(lines, "        " .. name)
    end
  end
  for _, control in ipairs(catalog.public) do
    declare("XTK_CTRL_" .. control.token:upper())
    for _, prop in ipairs(all_props(control)) do declare(prop[2]) end
    for _, def in ipairs(control_events(control)) do declare(def.id) end
  end
  for _, name in ipairs(sorted_enums()) do
    local def = catalog.enums[name]
    for _, member in ipairs(def.members) do declare(def.prefix .. member) end
  end
  for _, id in ipairs(py_ids(bindings.shorthands)) do declare(id) end
  for _, id in ipairs(py_ids(bindings.quads)) do declare(id) end
  for _, s in ipairs(bindings.stacks) do
    declare(s.prop)
    declare(s.value)
  end
  for _, id in ipairs({"XTK_CTRL_TREE", "XTK_CTRL_LISTITEM", "XTK_CTRL_TREEITEM", "XTK_CTRL_GROUPHEADER", "XTK_PROP_GROUPS", "XTK_PROP_REALIZED_FIRST", "XTK_PROP_ITEM_COUNT", "XTK_PROP_ITEM_HEIGHT",
    "XTK_PROP_ENABLED", "XTK_PROP_TAB_STOP", "XTK_PROP_TAB_INDEX", "XTK_PROP_TAB_NAV",
    "XTK_EVENT_REALIZE", "XTK_EVENT_KEY_DOWN", "XTK_EVENT_KEY_UP",
    "XTK_KEY_MOD_NONE", "XTK_KEY_MOD_SHIFT", "XTK_KEY_MOD_CTRL", "XTK_KEY_MOD_ALT", "XTK_KEY_MOD_META", "XTK_KEY_MOD_REPEAT",
    "XTK_PROP_STYLE_BG", "XTK_PROP_STYLE_BORDER", "XTK_PROP_STYLE_RADIUS",
    "XTK_PROP_STYLE_BORDER_W", "XTK_PROP_STYLE_OPACITY", "XTK_PROP_STYLE_TX", "XTK_PROP_STYLE_TY", "XTK_PROP_STYLE_SX",
    "XTK_PROP_STYLE_SY", "XTK_PROP_STYLE_ROTATION", "XTK_PROP_MOTION_IMPLICIT", "XTK_PROP_MOTION_ENTER_EXIT",
    "XTK_PROP_CONNECTED_CONFIG", "XTK_PROP_CONNECTED_KEY", "XTK_PROP_CONNECTED_COORD"}) do declare(id) end
  add(lines, "")
  return join(lines)
end

local function py_dict(entries) return "{" .. table.concat(entries, ", ") .. "}" end

local function py_spec(control)
  local props, events, short = {}, {}, {}
  for _, prop in ipairs(visible_props(control)) do
    props[#props + 1] = string.format('"%s": %s', py_ident(bind_name(prop)), py_prop_entry(prop))
  end
  for _, def in ipairs(control_events(control)) do
    events[#events + 1] = string.format('"%s": (%s, %s)', py_event_name(def), def.id, py_payload[def.payload][1])
  end
  for _, s in ipairs(shorthands(control)) do
    short[#short + 1] = string.format('"%s": (%s,)', s.name, table.concat(s.props, ", "))
  end
  for _, q in ipairs(quads(control)) do
    short[#short + 1] = string.format('"%s": (%s,)', q.name, table.concat(q.props, ", "))
  end
  local primary = primary_prop(control)
  local pre = {}
  if control.stack then pre[#pre + 1] = string.format("(%s, K_ENUM, %s)", control.stack.prop, control.stack.value) end
  for _, p in ipairs(presets(control)) do
    local v = p.kind == "bool" and (p.value == "true" and "True" or "False") or p.value
    pre[#pre + 1] = string.format("(%s, %s, %s)", p.id, p.kind == "bool" and "K_BOOL" or "K_ENUM", v)
  end
  local preset = #pre > 0 and ("(" .. table.concat(pre, ", ") .. ",)") or "()"
  return string.format("Spec(XTK_CTRL_%s, %s, %s, %s, %s, %s, %s, %s, %s)", (control.base_token or control.token):upper(),
    py_dict(props), py_dict(events), virtualized(control) and "True" or "False",
    control.model and ('"' .. control.model .. '"') or "None",
    primary and ("(" .. primary[2] .. ", " .. py_kind[primary[3]][1] .. ")") or "None",
    py_dict(short), preset, has_a11y(control) and "True" or "False")
end

local function spec_name(control) return "SPEC_" .. control_name(control):upper() end

local function cython_pxi()
  local lines = {}
  for _, name in ipairs(sorted_enums()) do
    local def = catalog.enums[name]
    add(lines, "", "", "class " .. enum_name(name) .. "(IntEnum):")
    for _, member in ipairs(def.members) do
      add(lines, "    " .. py_member(member) .. " = " .. def.prefix .. member)
    end
    local entries = {}
    for _, member in ipairs(def.members) do entries[#entries + 1] = py_literal(member) .. ": " .. def.prefix .. member end
    add(lines, "", "", "_E_" .. enum_name(name) .. " = " .. py_dict(entries))
  end
  local a11y = {}
  for _, prop in ipairs(a11y_props()) do
    a11y[#a11y + 1] = string.format('"%s": %s', py_ident(bind_name(prop)), py_prop_entry(prop))
  end
  add(lines, "", "", "A11Y_FIELDS = " .. py_dict(a11y), "", "")
  for _, control in ipairs(binding_controls()) do add(lines, spec_name(control) .. " = " .. py_spec(control)) end
  add(lines, "", "Key = KeyCode", "")
  return join(lines)
end

local function cython_py()
  local lines = {
    "from typing import NamedTuple",
    "",
    "from ._reconcile import El as _El, el as _el",
  }
  local specs = {}
  for _, control in ipairs(binding_controls()) do specs[#specs + 1] = spec_name(control) end
  add(lines, "from ._reconcile import " .. table.concat(specs, ", "))
  add(lines, "", "", "class TreeNode(NamedTuple):",
    "    text: str",
    "    icon: str | None = None",
    "    expanded: bool = False",
    "    disabled: bool = False",
    "    checked: bool = False",
    "    children: tuple = ()",
    "    unrealized: bool = False")
  add(lines, "", "", "class Tab(NamedTuple):",
    "    icon: str | None = None",
    "    label: str = \"\"",
    "    closable: bool = True")
  add(lines, "", "", "class Segment(NamedTuple):",
    "    text: str | None = None",
    "    icon: str | None = None",
    "    tip: str | None = None",
    "    disabled: bool = False")
  add(lines, "", "", "class NavBadge(NamedTuple):",
    "    mode: int = 0",
    "    value: int = 0",
    "    icon: str | None = None")
  add(lines, "", "", "class NavItem(NamedTuple):",
    "    kind: int",
    "    icon: str | None = None",
    "    label: str | None = None",
    "    expanded: bool = False",
    "    unrealized: bool = False",
    "    badge: NavBadge | None = None")
  add(lines, "", "", "def menusep():", "    return menuitem()", "", "",
    "sep = object()", "", "",
    "def _menu(entries):",
    "    items = []",
    "    for entry in entries:",
    "        if isinstance(entry, _El):",
    "            items.append(entry)",
    "        elif entry is sep:",
    "            items.append(menuitem())",
    "        else:",
    "            entry = dict(entry)",
    "            items.append(menuitem(entry.pop(\"label\"), **entry))",
    "    return menufly(*items)", "", "",
    "def context_menu(el, entries):",
    "    if not entries:",
    "        return el",
    "    el.kids.append(_menu(entries))",
    "    return el", "", "",
    "def popup(el, content):",
    "    el.kids.append(content)",
    "    return el")
  for _, control in ipairs(binding_controls()) do
    local name = py_ident(control_name(control))
    if control.token == "radiogroup" then
      add(lines, "", "", "def " .. name .. "(*children, header=None, items=None, **kw):",
        "    kids = ([text(header)] if header else []) + [radio(label) for label in items or ()]",
        "    return _el(" .. spec_name(control) .. ", tuple(kids) + children, kw)")
    elseif zig_extras[control.token] then
      add(lines, "", "", "def " .. name .. "(*children, menu=None, **kw):",
        "    kids = children + ((_menu(menu),) if menu else ())",
        "    return _el(" .. spec_name(control) .. ", kids, kw)")
    else
      add(lines, "", "", "def " .. name .. "(*children, **kw):",
        "    return _el(" .. spec_name(control) .. ", children, kw)")
    end
  end
  add(lines, "")
  return join(lines)
end

local py_models = {
  strings = {"items: Sequence[str] | None = None"},
  names = {"names: Sequence[str] | None = None"},
  tabs = {"items: Sequence[str | tuple[str | None, str] | Tab] | None = None"},
  segmented = {"items: Sequence[str | Segment] | None = None"},
  selector = {"items: Sequence[str | tuple[str | None, str] | tuple[str | None, str, bool]] | None = None"},
  tree = {"items: Sequence[TreeNode] | None = None"},
  nav = {
    "items: Sequence[NavKind | tuple[NavKind, str | None, str | None] | NavItem] | None = None",
    "titlebar: NavTitleBar | None = None",
    "title: str | None = None",
  },
}

local function py_type(prop)
  if not prop.values then return py_kind[prop[3]][2] end
  local lits = {}
  for _, member in ipairs(catalog.enums[prop.values].members) do lits[#lits + 1] = py_literal(member) end
  return enum_name(prop.values) .. " | Literal[" .. table.concat(lits, ", ") .. "]"
end

local function pyi_params(control)
  local params = {}
  local primary = primary_prop(control)
  if primary then
    params[#params + 1] = py_ident(bind_name(primary)) .. ": " .. py_type(primary) .. " | El[Msg] | None = None"
    params[#params + 1] = "/"
  end
  params[#params + 1] = "*children: El[Msg] | None"
  params[#params + 1] = "key: int | str | None = None"
  params[#params + 1] = "focus: bool | int | str | None = None"
  for _, prop in ipairs(visible_props(control)) do
    params[#params + 1] = py_ident(bind_name(prop)) .. ": " .. py_type(prop) .. " | None = None"
  end
  for _, s in ipairs(shorthands(control)) do params[#params + 1] = s.name .. ": float | None = None" end
  for _, q in ipairs(quads(control)) do
    params[#params + 1] = q.name .. ": tuple[float, float, float, float] | None = None"
  end
  if has_a11y(control) then params[#params + 1] = "a11y: A11y | None = None" end
  for _, def in ipairs(control_events(control)) do
    params[#params + 1] = py_event_name(def) .. ": " .. py_payload[def.payload][2] .. " | None = None"
  end
  if virtualized(control) then
    if control.token == "tree" then
      params[#params + 1] = "item: Callable[[int], El[Msg]] | None = None"
      params[#params + 1] = "virtual: Items[Msg] | None = None"
    else
      params[#params + 1] = "virtual: Items[Msg] | None = None"
      params[#params + 1] = "groups: tuple[Sequence[int], Callable[[int], El[Msg]]] | None = None"
    end
  end
  for _, param in ipairs(py_models[control.model] or {}) do params[#params + 1] = param end
  return params
end

local function pyi_a11y()
  local params = {"self", "*"}
  for _, prop in ipairs(a11y_props()) do
    params[#params + 1] = py_ident(bind_name(prop)) .. ": " .. py_type(prop) .. " | None = None"
  end
  return {"class A11y:", "    def __init__(", "        " .. table.concat(params, ",\n        ") .. ",", "    ) -> None: ..."}
end

local function cython_pyi()
  local lines = {
    "from collections.abc import Callable, Mapping, Sequence",
    "from enum import IntEnum",
    "from typing import Any, Final, Generic, Literal, NamedTuple, TypeVar",
    "",
    "from ._reconcile import KeyEvent, KeyMod, ScrollPos, SelRange, LinearGrad, Dl, selranges_has, selranges_count",
    "",
    'Msg = TypeVar("Msg")',
    'Sub = TypeVar("Sub")',
    "",
    "",
    "class El(Generic[Msg]): ...",
    "",
    "",
    "class Items(Generic[Msg]): ...",
    "",
    "",
    "class TreeNode(NamedTuple):",
    "    text: str",
    "    icon: str | None = ...",
    "    expanded: bool = ...",
    "    disabled: bool = ...",
    "    checked: bool = ...",
    "    children: tuple[TreeNode, ...] = ...",
    "    unrealized: bool = ...",
    "class Tab(NamedTuple):",
    "    icon: str | None = ...",
    "    label: str = ...",
    "    closable: bool = ...",
    "class Segment(NamedTuple):",
    "    text: str | None = ...",
    "    icon: str | None = ...",
    "    tip: str | None = ...",
    "    disabled: bool = ...",
    "class NavBadge(NamedTuple):",
    "    mode: BadgeMode | int = ...",
    "    value: int = ...",
    "    icon: str | None = ...",
    "class NavItem(NamedTuple):",
    "    kind: NavKind",
    "    icon: str | None = ...",
    "    label: str | None = ...",
    "    expanded: bool = ...",
    "    unrealized: bool = ...",
    "    badge: NavBadge | None = ...",
    "Sep = object",
    "sep: Final[Sep]",
    "def menusep() -> El[Any]: ...",
    "def context_menu(el: El[Msg], entries: Sequence[Mapping[str, Any] | Sep | El[Msg]], /) -> El[Msg]: ...",
    "def popup(el: El[Msg], content: El[Msg], /) -> El[Msg]: ...",
    "def items(count: int, item: Callable[[int], El[Msg]], /) -> Items[Msg]: ...",
    "def map_msg(f: Callable[[Sub], Msg], el: El[Sub], /) -> El[Msg]: ...",
    "def memo(key: object, revision: object, build: Callable[[], El[Msg]], /) -> El[Msg]: ...",
    "def static(key: object, build: Callable[[], El[Msg]], /) -> El[Msg]: ...",
    "def region(key: object, build: Callable[[], El[Msg]], /) -> El[Msg]: ...",
    "def invalidate(key: object, /) -> bool: ...",
    "def set_backdrop(backdrop: Backdrop | int, /) -> bool: ...",
    "class PixelFormat(IntEnum):",
    "    BGRA8: int",
    "    RGBA8: int",
    "    BGRA8_PREMUL: int",
    "    RGBA8_PREMUL: int",
    "def image_source(path: str, /) -> int: ...",
    "def image_pixels(pixels: bytes | bytearray | memoryview, width: int, height: int, stride: int = 0, format: PixelFormat | int = PixelFormat.BGRA8, /) -> int: ...",
    "def image_pixels_update(res: int, pixels: bytes | bytearray | memoryview, width: int, height: int, stride: int = 0, format: PixelFormat | int = PixelFormat.BGRA8, /) -> bool: ...",
    "def image_pixels_free(res: int, /) -> None: ...",
    "def animations_enabled() -> bool: ...",
    "def set_animations(mode: int, /) -> None: ...",
    "def styled(el: El[Msg], *, bg: int | None = None, border: int | None = None, radius: float | None = None, border_w: float | None = None, opacity: float | None = None, tx: float | None = None, ty: float | None = None, sx: float | None = None, sy: float | None = None, rot: float | None = None) -> El[Msg]: ...",
    "def motion(el: El[Msg], *, implicit_mask: int = 0, opacity_dur: float = 0, transform_dur: float = 0, brush_dur: float = 0, enter_exit: ThemeTransitionKind | int | None = None) -> El[Msg]: ...",
    "def connected(el: El[Msg], key: str, kind: ConnectedKind | int, /) -> El[Msg]: ...",
    "def connected_coord(el: El[Msg], key: str, /) -> El[Msg]: ...",
    "def nav_transition(prev: int, next: int, mode: NavPaneMode | int, /) -> int: ...",
    "",
    "",
  }
  for _, l in ipairs(pyi_a11y()) do add(lines, l) end
  for _, name in ipairs(sorted_enums()) do
    add(lines, "", "", "class " .. enum_name(name) .. "(IntEnum):")
    for _, member in ipairs(catalog.enums[name].members) do add(lines, "    " .. py_member(member) .. ": int") end
  end
  add(lines, "", "", "Key = KeyCode")
  for _, control in ipairs(binding_controls()) do
    local params = pyi_params(control)
    if control.token == "radiogroup" then
      params[#params + 1] = "header: str | None = None"
      params[#params + 1] = "items: Sequence[str] | None = None"
    elseif zig_extras[control.token] then
      params[#params + 1] = "menu: Sequence[Mapping[str, Any] | Sep] | None = None"
    end
    add(lines, "", "", "def " .. py_ident(control_name(control)) .. "(",
      "    " .. table.concat(params, ",\n    ") .. ",", ") -> El[Msg]: ...")
  end
  add(lines, "")
  return join(lines)
end

local function cython(out)
  io.writefile(path.join(out, "_ids.pxi"), cython_ids())
  io.writefile(path.join(out, "_controls.pxi"), cython_pxi())
  io.writefile(path.join(out, "_controls.py"), cython_py())
  io.writefile(path.join(out, "_controls.pyi"), cython_pyi())
end

local hs_keywords = {}
for _, word in ipairs({
  "case", "class", "data", "default", "deriving", "do", "else", "foreign", "if", "import", "in", "infix", "infixl",
  "infixr", "instance", "let", "module", "newtype", "of", "then", "type", "where", "forall", "mdo", "rec", "proc",
}) do hs_keywords[word] = true end

local hs_prelude = {}
for word in ([[
all and any appendFile asTypeOf break concat concatMap const curry cycle drop dropWhile either error
errorWithoutStackTrace even filter flip fromIntegral fst gcd getChar getContents getLine head id init interact
ioError iterate last lcm lex lines lookup map mapM_ maybe not notElem odd or otherwise print putChar putStr putStrLn
read readFile readIO readLn readParen reads realToFrac repeat replicate reverse scanl scanl1 scanr scanr1 seq
sequence_ showChar showParen showString shows snd span splitAt subtract tail take takeWhile uncurry undefined unlines
until unwords unzip unzip3 userError words writeFile zip zip3 zipWith zipWith3 abs acos acosh asin asinh atan atan2
atanh ceiling compare cos cosh decodeFloat div divMod elem encodeFloat enumFrom enumFromThen enumFromThenTo
enumFromTo exp exponent fail floatDigits floatRadix floatRange floor fmap foldMap foldl foldl' foldl1 foldr foldr1
fromEnum fromInteger fromRational isDenormalized isIEEE isInfinite isNaN isNegativeZero length liftA2 log logBase mapM
mappend max maxBound maximum mconcat mempty min minBound minimum mod negate null pi pred product properFraction pure
quot quotRem readList readsPrec recip rem return round scaleFloat sequence sequenceA show showList showsPrec
significand signum sin sinh sqrt succ sum tan tanh toEnum toInteger toRational traverse truncate
]]):gmatch("%S+") do hs_prelude[word] = true end

local function hs_ident(name) return hs_keywords[name] and (name .. "_") or name end

local hs_tags = {text = "TextBlock"}

local function hs_tag(control)
  local token = control.base_token or control.token
  return hs_tags[token] or camel(token)
end

local function hs_variant(c_name, member)
  local digits, rest = member:match("^(%d+)(.*)$")
  if digits then member = rest .. digits end
  return variant(member)
end

local function hs_ctor(c_name, member) return enum_name(c_name) .. hs_variant(c_name, member) end

local function hs_label(c_name, member) return (hs_variant(c_name, member):gsub("^%u", string.lower)) end

local hs_kind = {
  bool = {"P.Bool", "VBool v"},
  i32 = {"P.Int", "VI32 (P.fromIntegral v)"},
  f32 = {"P.Float", "VF32 v"},
  f64 = {"P.Double", "VF64 v"},
  color = {"Word32", "VColor v"},
  string = {"T.Text", "VStr v"},
  resource = {"Word64", "VRes v"},
  bytes = {"B.ByteString", "VBytes v"},
  selranges = {"[SelRange]", "VBytes (encodeSelRanges v)"},
  grad = {"LinearGrad", "VBytes (encodeGrad v)"},
  f32s = {"[P.Float]", "VBytes (encodeFloats v)"},
  points = {"[(P.Float, P.Float)]", "VBytes (encodePoints v)"},
  dates = {"[P.Int]", "VBytes (encodeDates v)"},
  densities = {"[(P.Int, [Word32])]", "VBytes (encodeDensities v)"},
}

local hs_payload = {
  bool = {"P.Bool", "HBool"},
  i32 = {"P.Int", "HI32"},
  f32 = {"P.Float", "HF32"},
  f64 = {"P.Double", "HF64"},
  string = {"T.Text", "HStr"},
  query = {"QueryEvent", "HQuery"},
  rating = {"RatingEvent", "HRating"},
  index_bool = {"IndexBoolEvent", "HIndexBool"},
  range = {"RangeEvent", "HRange"},
  ranges = {"RangesEvent", "HRanges"},
  scroll = {"ScrollPos", "HScroll"},
  move = {"MoveEvent", "HMove"},
  date_range = {"DateRange", "HDates"},
}

local function hs_value(prop)
  if prop.values then return enum_name(prop.values), "VEnum (toC v)" end
  local spec = hs_kind[prop[3]]
  return spec[1], spec[2]
end

local function hs_signature(control)
  local name = hs_ident(control_name(control))
  local tag = hs_tag(control)
  local primary = primary_prop(control)
  local args, params, ops = {}, {}, {}
  if primary then
    args[#args + 1] = "T.Text"
    params[#params + 1] = "t"
    ops[#ops + 1] = "prop #{const " .. primary[2] .. "} (VStr t)"
  end
  if control.stack then ops[#ops + 1] = "prop #{const " .. control.stack.prop .. "} (VEnum #{const " .. control.stack.value .. "})" end
  for _, p in ipairs(presets(control)) do
    local v = p.kind == "bool" and ("VBool " .. (p.value == "true" and "P.True" or "P.False")) or ("VEnum #{const " .. p.value .. "}")
    ops[#ops + 1] = "prop #{const " .. p.id .. "} (" .. v .. ")"
  end
  args[#args + 1] = "[Attr " .. tag .. " msg]"
  params[#params + 1] = "as"
  local kids = "[]"
  if is_parent(control) then
    args[#args + 1] = "[El msg]"
    params[#params + 1] = "ks"
    kids = "ks"
  elseif control.token == "dropdown" or control.token == "split" or control.token == "togglesplit" then
    args[#args + 1] = "[El msg]"
    params[#params + 1] = "ks"
    kids = "(case ks of { [] -> []; _ -> [element #{const XTK_CTRL_MENUFLY} [] ks] })"
  end
  local attrs = #ops > 0 and ("(" .. table.concat(ops, " : ") .. " : as)") or "as"
  return {
    name .. " :: " .. table.concat(args, " -> ") .. " -> El msg",
    name .. " " .. table.concat(params, " ") .. " = element #{const XTK_CTRL_" .. (control.base_token or control.token):upper()
      .. "} " .. attrs .. " " .. kids,
  }
end

local function haskell_controls()
  local lines = {
    "{-# LANGUAGE DataKinds #-}",
    "{-# LANGUAGE NoImplicitPrelude #-}",
    "",
    "module Xent.Controls where",
    "",
    "#include \"xtk/xtk.h\"",
    "#include \"xtk/xtk_catalog.h\"",
    "",
    "import qualified Prelude as P",
    "import qualified Data.ByteString as B",
    "import qualified Data.Text as T",
    "import Data.Bits ((.&.))",
    "import Data.Word (Word32)",
    "import GHC.OverloadedLabels (IsLabel (..))",
    "import Xent.Runtime (Attr, El, Value (..), XEnum (..), element, prop, withKids)",
  }
  add(lines, "",
    "data KeyEvent = KeyEvent",
    "  { keyCode :: !KeyCode",
    "  , keyCtrl :: !P.Bool",
    "  , keyShift :: !P.Bool",
    "  , keyAlt :: !P.Bool",
    "  , keyMeta :: !P.Bool",
    "  , keyRepeat :: !P.Bool",
    "  } deriving (P.Eq, P.Show)",
    "",
    "decodeKeyEvent :: Word32 -> Word32 -> KeyEvent",
    "decodeKeyEvent c m = KeyEvent",
    "  { keyCode = if c P.<= P.fromIntegral (P.fromEnum (P.maxBound :: KeyCode)) then P.toEnum (P.fromIntegral c) else KeyCodeNone",
    "  , keyCtrl = (m .&. #{const XTK_KEY_MOD_CTRL}) P./= 0",
    "  , keyShift = (m .&. #{const XTK_KEY_MOD_SHIFT}) P./= 0",
    "  , keyAlt = (m .&. #{const XTK_KEY_MOD_ALT}) P./= 0",
    "  , keyMeta = (m .&. #{const XTK_KEY_MOD_META}) P./= 0",
    "  , keyRepeat = (m .&. #{const XTK_KEY_MOD_REPEAT}) P./= 0",
    "  }")
  for _, name in ipairs(sorted_enums()) do
    local def = catalog.enums[name]
    local ctors = {}
    for _, member in ipairs(def.members) do ctors[#ctors + 1] = hs_ctor(name, member) end
    add(lines, "", "data " .. enum_name(name), "  = " .. table.concat(ctors, "\n  | "),
      "  deriving (P.Eq, P.Ord, P.Show, P.Enum, P.Bounded)", "",
      "instance XEnum " .. enum_name(name) .. " where")
    for _, member in ipairs(def.members) do
      add(lines, "  toC " .. hs_ctor(name, member) .. " = #{const " .. def.prefix .. member .. "}")
    end
    for _, member in ipairs(def.members) do
      add(lines, "", "instance IsLabel \"" .. hs_label(name, member) .. "\" " .. enum_name(name) .. " where",
        "  fromLabel = " .. hs_ctor(name, member))
    end
  end
  for _, control in ipairs(catalog.public) do add(lines, "", "data " .. hs_tag(control)) end
  for _, control in ipairs(binding_controls()) do
    local sig = hs_signature(control)
    add(lines, "", sig[1], sig[2])
  end
  add(lines, "",
    "menusep :: El msg",
    "menusep = element #{const XTK_CTRL_MENUITEM} [] []", "",
    "colitemOf :: [Attr Colitem msg] -> [El msg] -> El msg",
    "colitemOf = element #{const XTK_CTRL_COLITEM}", "",
    "contextMenu :: [El msg] -> El msg -> El msg",
    "contextMenu items el = withKids el [element #{const XTK_CTRL_MENUFLY} [] items]", "",
    "popup :: El msg -> El msg -> El msg",
    "popup content el = withKids el [content]", "",
    "radiogroupOf :: P.Maybe T.Text -> [T.Text] -> [Attr Radiogroup msg] -> El msg",
    "radiogroupOf header items as = element #{const XTK_CTRL_RADIOGROUP} as (hd header P.++ P.map one items)",
    "  where",
    "    hd P.Nothing = []",
    "    hd (P.Just h) = [text h []]",
    "    one t = radio t []")
  add(lines, "")
  return join(lines)
end

local function hs_event_name(def)
  return hs_ident((def.token:gsub("^on(%l)", function(ch) return "on" .. ch:upper() end)))
end

local hs_models = {
  strings = {{"items", "[T.Text]", "model (MStrings v)"}},
  names = {{"names", "[T.Text]", "model (MStrings v)"}},
  tabs = {{"items", "[TabPage]", "model (MTabs v)"}},
  segmented = {{"items", "[Segment]", "model (MSegments v)"}},
  selector = {{"items", "[(P.Maybe T.Text, T.Text, P.Bool)]", "model (MSelector v)"}},
  tree = {{"items", "[TreeNode]", "model (MTree v)"}},
  nav = {
    {"items", "[NavItem NavKind BadgeMode]", "navItems [navItemC toC toC i | i <- v]"},
    {"windowTitlebar", "NavTitleBar", "navTitlebar (P.fromEnum v)"},
    {"appTitle", "T.Text", "navTitle v"},
  },
}

local function hs_quad_body(q)
  local parts = {}
  for i, id in ipairs(q.props) do parts[#parts + 1] = "(#{const " .. id .. "}, VF32 " .. ({"l", "t", "r", "b"})[i] .. ")" end
  return "props [" .. table.concat(parts, ", ") .. "]"
end

local function attr_groups()
  local order, groups = {}, {}
  local function slot(name)
    if not groups[name] then
      groups[name] = {}
      order[#order + 1] = name
    end
    return groups[name]
  end
  local function put(name, inst)
    local g = slot(name)
    for _, have in ipairs(g) do
      if have.tag == inst.tag then return end
    end
    g[#g + 1] = inst
  end
  for _, control in ipairs(catalog.public) do
    local tag = hs_tag(control)
    for _, prop in ipairs(plain_props(control)) do
      local vtype, value = hs_value(prop)
      put(hs_ident(bind_name(prop)), {tag = tag, vtype = vtype, body = "prop #{const " .. prop[2] .. "} (" .. value .. ")"})
    end
    for _, s in ipairs(shorthands(control)) do
      local parts = {}
      for _, id in ipairs(s.props) do parts[#parts + 1] = "(#{const " .. id .. "}, VF32 v)" end
      put(s.name, {tag = tag, vtype = "P.Float", body = "props [" .. table.concat(parts, ", ") .. "]"})
    end
    for _, q in ipairs(quads(control)) do put(q.name, {tag = tag, quad = true, body = hs_quad_body(q)}) end
    for _, m in ipairs(hs_models[control.model] or {}) do put(m[1], {tag = tag, vtype = m[2], body = m[3]}) end
    if has_a11y(control) then put("a11y", {tag = tag, vtype = "[A11y]", body = "a11yAttr v"}) end
    for _, def in ipairs(control_events(control)) do
      do
        local payload = hs_payload[def.payload]
        local event = "#{const " .. def.id .. "}"
        if def.payload == "key" then
          put(hs_event_name(def), {tag = tag, vtype = "KeyEvent", key_handler = true, body = "on " .. event .. " (HKey (\\c m -> f (decodeKeyEvent c m)))"})
        elseif payload then
          put(hs_event_name(def), {tag = tag, vtype = payload[1], handler = true, body = "on " .. event .. " (" .. payload[2] .. " f)"})
        else
          put(hs_event_name(def), {tag = tag, vtype = nil, msg = true, body = "on " .. event .. " (HValue m)"})
        end
      end
    end
  end
  return order, groups
end

local function uniform(group)
  for _, inst in ipairs(group) do
    if inst.vtype ~= group[1].vtype or inst.body ~= group[1].body or inst.quad ~= group[1].quad or inst.key_handler ~= group[1].key_handler then return false end
  end
  return true
end

local function mixed_form(group)
  local has_msg, has_handler = false, false
  for _, inst in ipairs(group) do
    has_msg = has_msg or inst.msg
    has_handler = has_handler or inst.handler
  end
  return has_msg and has_handler
end

local function method_sig(name, inst, vtype)
  if inst.quad then return name .. " :: P.Float -> P.Float -> P.Float -> P.Float -> Attr c msg", name .. " l t r b" end
  if inst.msg then return name .. " :: msg -> Attr c msg", name .. " m" end
  if inst.key_handler then return name .. " :: (" .. vtype .. " -> P.Maybe msg) -> Attr c msg", name .. " f" end
  if inst.handler then return name .. " :: (" .. vtype .. " -> msg) -> Attr c msg", name .. " f" end
  return name .. " :: " .. vtype .. " -> Attr c msg", name .. " v"
end

local function class_name(name) return "Has" .. (name:gsub("_$", ""):gsub("^%l", string.upper)) end

local function haskell_attr()
  local lines = {
    "{-# LANGUAGE NoImplicitPrelude #-}",
    "{-# LANGUAGE TypeFamilies #-}",
    "",
    "module Xent.Attr where",
    "",
    "#include \"xtk/xtk.h\"",
    "",
    "import qualified Prelude as P",
    "import qualified Data.ByteString as B",
    "import qualified Data.Text as T",
    "import Data.Word (Word32, Word64)",
    "import Xent.Controls hiding (%HIDE%)",
    "import Xent.Runtime",
  }
  local order, groups = attr_groups()
  local hide = {}
  for _, control in ipairs(binding_controls()) do
    if groups[hs_ident(control_name(control))] then hide[#hide + 1] = hs_ident(control_name(control)) end
  end
  lines[12] = #hide > 0 and ("import Xent.Controls hiding (" .. table.concat(hide, ", ") .. ")") or "import Xent.Controls"
  for _, name in ipairs(order) do
    local group = groups[name]
    local cls = class_name(name)
    if mixed_form(group) then
      local family = cls:gsub("^Has", "") .. "V"
      add(lines, "", "class " .. cls .. " c where", "  type " .. family .. " c msg",
        "  " .. name .. " :: " .. family .. " c msg -> Attr c msg")
      for _, inst in ipairs(group) do
        local arg = inst.msg and "msg" or ("(" .. inst.vtype .. " -> msg)")
        add(lines, "", "instance " .. cls .. " " .. inst.tag .. " where",
          "  type " .. family .. " " .. inst.tag .. " msg = " .. arg,
          "  " .. name .. " " .. (inst.msg and "m" or "f") .. " = " .. inst.body)
      end
    elseif uniform(group) then
      local sig, head = method_sig(name, group[1], group[1].vtype)
      add(lines, "", "class " .. cls .. " c where", "  " .. sig, "  " .. head .. " = " .. group[1].body)
      for _, inst in ipairs(group) do add(lines, "", "instance " .. cls .. " " .. inst.tag) end
    else
      local family = cls:gsub("^Has", "") .. "V"
      local sig = method_sig(name, group[1], family .. " c")
      add(lines, "", "class " .. cls .. " c where", "  type " .. family .. " c", "  " .. sig)
      for _, inst in ipairs(group) do
        local _, head = method_sig(name, inst, "")
        add(lines, "", "instance " .. cls .. " " .. inst.tag .. " where",
          "  type " .. family .. " " .. inst.tag .. " = " .. (inst.vtype or "()"),
          "  " .. head .. " = " .. inst.body)
      end
    end
  end
  local virtual, grouped = {}, {}
  for _, control in ipairs(catalog.public) do
    if virtualized(control) then
      virtual[#virtual + 1] = hs_tag(control)
      if control.token ~= "tree" then grouped[#grouped + 1] = hs_tag(control) end
    end
  end
  add(lines, "", "class HasVirtualItems c where",
    "  virtualItems :: P.Int -> (P.Int -> El msg) -> Attr c msg",
    "  virtualItems = items_")
  for _, tag in ipairs(virtual) do add(lines, "", "instance HasVirtualItems " .. tag) end
  add(lines, "", "treeItem :: (P.Int -> El msg) -> Attr Tree msg",
    "treeItem = items_ 0")
  add(lines, "", "class HasGroups c where",
    "  groups :: [P.Int] -> (P.Int -> El msg) -> Attr c msg",
    "  groups = groups_")
  for _, tag in ipairs(grouped) do add(lines, "", "instance HasGroups " .. tag) end
  add(lines, "")
  return join(lines), order, groups
end

local function haskell_a11y()
  local lines = {
    "{-# LANGUAGE NoImplicitPrelude #-}",
    "",
    "module Xent.A11y where",
    "",
    "#include \"xtk/xtk.h\"",
    "",
    "import qualified Prelude as P",
    "import qualified Data.ByteString as B",
    "import qualified Data.Text as T",
    "import Xent.Controls",
    "import Xent.Runtime (A11y, Value (..), XEnum (..), a11yField)",
  }
  for _, prop in ipairs(a11y_props()) do
    local vtype, value = hs_value(prop)
    local name = hs_ident(bind_name(prop))
    add(lines, "", name .. " :: " .. vtype .. " -> A11y", name .. " v = a11yField #{const " .. prop[2] .. "} (" .. value .. ")")
  end
  add(lines, "")
  return join(lines)
end

local hs_common = {
  "w", "h", "grow", "shrink", "gap", "p", "px", "py", "m", "mx", "my", "ml", "mt", "mr", "mb", "padding", "margin",
  "items", "justify", "wrap", "fill", "alignself", "fontsize", "fontweight", "fontfamily", "fg", "textwrap", "style",
  "icon", "enabled", "checked", "sel", "selranges", "value", "tip", "a11y", "lang", "tabstop", "tabindex", "tabnav", "itemh",
  "virtualItems", "treeItem", "dl", "stroke", "strokewidth", "stretch",
}

local function haskell_prelude(attr_names, groups)
  local controls = {}
  for _, control in ipairs(binding_controls()) do controls[hs_ident(control_name(control))] = true end
  local have = {}
  for _, name in ipairs(attr_names) do have[name] = true end
  local twins = {}
  for _, name in ipairs(attr_names) do
    if controls[name] then twins[#twins + 1] = name end
  end
  local twin = {}
  for _, name in ipairs(twins) do twin[name] = true end
  local exported = {}
  for _, name in ipairs(attr_names) do
    if (name:match("^on%u") or name:match("^onBackrequested")) and not twin[name] then exported[#exported + 1] = name end
  end
  for _, name in ipairs(hs_common) do
    if have[name] and not twin[name] then exported[#exported + 1] = name end
  end
  local clash = {}
  local seen = {}
  local function mark(name)
    if hs_prelude[name] and not seen[name] then
      seen[name] = true
      clash[#clash + 1] = name
    end
  end
  for _, control in ipairs(binding_controls()) do mark(hs_ident(control_name(control))) end
  for _, name in ipairs(exported) do mark(name) end
  for _, name in ipairs({"key", "focus", "memo", "static", "region", "run"}) do mark(name) end
  table.sort(clash)
  local hidden = #clash > 0 and (" hiding (" .. table.concat(clash, ", ") .. ")") or ""
  local lines = {"module Xent.Prelude", "  ( module Prelude", "  , module Xent", "  , Text"}
  for _, name in ipairs(exported) do add(lines, "  , " .. name) end
  for _, name in ipairs(twins) do add(lines, "  , " .. name .. "'") end
  add(lines, "  ) where", "", "import Data.Text (Text)", "import Data.Word (Word64)", "import Prelude" .. hidden, "import Xent")
  add(lines, "import Xent.Attr (" .. table.concat(exported, ", ") .. ")", "import qualified Xent.Attr as A")
  for _, name in ipairs(twins) do
    local group = groups[name]
    local cls = class_name(name)
    if uniform(group) and not group[1].event then
      local vt = (group[1].vtype or "()"):gsub("T%.Text", "Text"):gsub("P%.", "")
      add(lines, "", name .. "' :: A." .. cls .. " c => " .. vt .. " -> Attr c msg")
    elseif not mixed_form(group) then
      local family = cls:gsub("^Has", "") .. "V"
      add(lines, "", name .. "' :: A." .. cls .. " c => A." .. family .. " c -> Attr c msg")
    end
    add(lines, name .. "' v = A." .. name .. " v")
  end
  add(lines, "")
  return join(lines)
end

local function haskell(out)
  io.writefile(path.join(out, "Controls.hsc"), haskell_controls())
  local attr, names, groups = haskell_attr()
  io.writefile(path.join(out, "Attr.hsc"), attr)
  io.writefile(path.join(out, "A11y.hsc"), haskell_a11y())
  io.writefile(path.join(out, "Prelude.hs"), haskell_prelude(names, groups))
end

local go_c_used = {}

local function go_c(sym)
  go_c_used[sym] = true
  return "c" .. sym
end

local go = bindings.go

local function set_of(list)
  local out = {}
  for _, v in ipairs(list or {}) do out[v] = true end
  return out
end

local go_hidden, go_drop, go_sparse = set_of(go.hidden), set_of(go.drop), set_of(go.sparse)
local go_uncontrolled, go_zero_based = set_of(go.uncontrolled), go.zero_based

local function go_words(id)
  local name = id:lower():gsub("^%l", string.upper):gsub("_(%w)", string.upper)
  for _, word in ipairs(go.initialisms) do
    name = (name .. "|"):gsub(word .. "([%u|])", word:upper() .. "%1"):gsub("|$", "")
  end
  return name
end

local function go_control_name(control)
  if control.stack then return camel(control.stack.name) end
  return go.controls[control.token] or camel(control.api)
end

local function go_field(control, id)
  local token = control.token
  local special = (go.control_negate[token] or {})[id] or (go.control_fields[token] or {})[id] or go.negate[id]
    or go.fields[id]
  if special then return special end
  local name = id:gsub("^XTK_PROP_", "")
  for _, prefix in ipairs(go.prefixes[token] or {}) do
    if name:sub(1, #prefix) == prefix then
      name = name:sub(#prefix + 1)
      break
    end
  end
  return go_words((name:gsub("_F32$", ""):gsub("_F64$", "")))
end

local function go_negated(control, id)
  return (go.control_negate[control.token] or {})[id] ~= nil or go.negate[id] ~= nil
end

local function go_enum_name(c_name) return go.enums[c_name] or enum_name(c_name) end

local function go_enum(c_name)
  local def = catalog.enums[c_name]
  local ename = go_enum_name(c_name)
  local base = go_zero_based[c_name] and "" or " + 1"
  local lines = {"type " .. ename .. " uint32", "", "const ("}
  for _, member in ipairs(def.members) do
    local short = (go.members[c_name] or {})[member] or (member:find("^%d") and member) or go_words(member)
    add(lines, "\t" .. ename .. short .. " " .. ename .. " = " .. ename .. "(" .. go_c(def.prefix .. member) .. base .. ")")
  end
  add(lines, ")")
  return join(lines)
end

local go_scalar = {
  bool = {"bool", "b.bool"},
  i32 = {"int", "b.int"},
  f32 = {"float64", "b.f32"},
  f64 = {"float64", "b.f64"},
  color = {"Color", "b.color"},
  string = {"string", "b.str"},
  resource = {"ImageSource", "b.image"},
  selranges = {"[]SelRange", "b.selRanges"},
  points = {"[]Point", "b.points"},
  f32s = {"[]float64", "b.f32s"},
  date = {"Date", "b.date"},
  time = {"TimeOfDay", "b.time"},
  weekday = {"time.Weekday", "b.weekday"},
  duration = {"time.Duration", "b.millis"},
  files = {"[]string", "b.files"},
  decorations = {"TextDecorations", "b.decorations"},
}

local go_nonzero = {
  bool = "%s", string = '%s != ""', i32 = "%s != 0", f32 = "%s != 0", f64 = "%s != 0", color = "%s != 0",
  date = "%s != (Date{})", selranges = "%s != nil", points = "%s != nil", f32s = "%s != nil",
  resource = "%s != nil", duration = "%s != 0", files = "%s != nil", decorations = "%s != 0", time = "%s != nil",
}

local go_payload = {
  bool = {"func(bool) Msg", "b.onBool"},
  i32 = {"func(int) Msg", "b.onInt"},
  f32 = {"func(float64) Msg", "b.onF32"},
  f64 = {"func(float64) Msg", "b.onF64"},
  string = {"func(string) Msg", "b.onStr"},
  query = {"func(text string, index int) Msg", "b.onQuery"},
  rating = {"func(float64) Msg", "b.onF64"},
  index_bool = {"func(index int, on bool) Msg", "b.onIndexBool"},
  range = {"func(start, end float64) Msg", "b.onRange"},
  ranges = {"func(ranges []SelRange, lead int) Msg", "b.onRanges"},
  scroll = {"func(ScrollPos) Msg", "b.onScroll"},
  move = {"func(from, to int) Msg", "b.onMove"},
  key = {"func(KeyEvent) Msg", "b.onKey"},
  none = {"Msg", "b.onMsg"},
}

local function go_enum_event(name) return {"func(" .. name .. ") Msg", "onEnum(b, "} end

local go_event_types = {
  datepicker = {value_changed = {"func(Date) Msg", "b.onDate"}},
  timepicker = {value_changed = {"func(TimeOfDay) Msg", "b.onTime"}},
  colorpicker = {value_changed = {"func(Color) Msg", "b.onColor"}},
  calendar = {
    date_select = {"func(date Date, selected bool) Msg", "b.onDateSelect"},
    display_changed = go_enum_event("CalendarDisplayMode"),
  },
  nav = {display_changed = go_enum_event("NavDisplayMode")},
  checkbox = {change_i32 = {"func(CheckState) Msg", "b.onCheckState"}},
  dialog = {close = {"func(DialogResult) Msg", "b.onDialogResult"}},
  teachtip = {close = {"func(TipCloseReason) Msg", "b.onTipClose"}},
  infobar = {close = {"Msg", "b.onMsg"}},
  refresh = {refresh = {"Msg", "b.onMsg"}},
  commandbar = {overflow_changing = go_enum_event("DynamicOverflowAction")},
}

local go_event_kinds = {
  selection_changed = {"func(start, length int) Msg", "b.onSelection"},
  drop_files = {"func([]string) Msg", "b.onFiles"},
  drag_completed = go_enum_event("DropOperation"),
}

local go_children = {{"Children", "Elements", "b.attach(id, e.Children)"}}
local go_content = {{"Content", "Element", "b.attach(id, e.Content)"}}
local go_strings = {{"Items", "[]string", "b.strings(id, e.Items)"}}
local go_menu = {{"Menu", "Menu", "b.menu(id, e.Menu)"}}

local function go_slot(field, key, value)
  return {field, "Element", function() return "b.slot(id, \"" .. key .. "\", " .. go_c(value) .. ", e." .. field .. ")" end}
end

local function go_rows(groups, names)
  local out = {{"Header", "Element", "b.listHeader(id, e.Header)"}, {"Count", "int"}, {"Item", "func(i int) Element"}}
  if groups then
    out[#out + 1] = {"Groups", "[]int"}
    out[#out + 1] = {"GroupHeader", "func(group int) Element"}
  end
  if names then out[#out + 1] = {"Names", "[]string", "b.names(id, e.Names)"} end
  out[#out + 1] = {nil, nil, "b.rows(id, e.Count, e.Item, "
    .. (groups and "e.Groups, e.GroupHeader)" or "nil, nil)")}
  return out
end

local go_brushes = {
  {"Fill", "Brush", function()
    return "b.brush(id, " .. go_c("XTK_PROP_SHAPE_FILL") .. ", " .. go_c("XTK_PROP_SHAPE_FILL_GRAD") .. ", e.Fill)"
  end},
  {"Stroke", "Brush", function()
    return "b.brush(id, " .. go_c("XTK_PROP_SHAPE_STROKE") .. ", " .. go_c("XTK_PROP_SHAPE_STROKE_GRAD") .. ", e.Stroke)"
  end},
}

local go_parts = {
  row = go_children, column = go_children, card = go_children, flip = go_children, commandbar = go_children,
  scroll = go_content, expander = go_content, refresh = go_content, frame = go_content, flyout = go_content,
  dialog = go_content, appbarelement = go_content, infobar = go_content,
  tooltip = {{"Target", "Element"}},
  canvas = {{"Drawing", "*Drawing", "b.drawing(id, e.Drawing)"}, go_children[1]},
  teachtip = {go_content[1], go_slot("Hero", "hero", "XTK_TIP_SLOT_HERO")},
  splitview = {
    {"Content", "Element", function() return "b.wrap(id, " .. go_c("XTK_CTRL_SPLITBODY") .. ", e.Content)" end},
    {"Pane", "Element", function() return "b.wrap(id, " .. go_c("XTK_CTRL_SPLITPANE") .. ", e.Pane)" end},
  },
  titlebar = {
    go_slot("LeftHeader", "left-header", "XTK_TITLE_BAR_SLOT_LEFT_HEADER"),
    go_slot("Content", "content", "XTK_TITLE_BAR_SLOT_CONTENT"),
    go_slot("RightHeader", "right-header", "XTK_TITLE_BAR_SLOT_RIGHT_HEADER"),
  },
  nav = {
    {"Items", "[]NavItem"}, {"AppTitle", "string"},
    {"WindowTitleBar", "NavTitleBar", "b.nav(id, e.Items, e.WindowTitleBar, e.AppTitle)"},
    go_slot("PaneHeader", "pane-header", "XTK_NAV_SLOT_HEADER"),
    go_slot("PaneCustomContent", "pane-custom", "XTK_NAV_SLOT_CUSTOM"),
    go_slot("PaneFooter", "pane-footer", "XTK_NAV_SLOT_FOOTER"),
    go_slot("Search", "search", "XTK_NAV_SLOT_SEARCH"),
    go_slot("PageHeader", "page-header", "XTK_NAV_SLOT_PAGE_HEADER"),
    go_slot("ContentOverlay", "content-overlay", "XTK_NAV_SLOT_CONTENT_OVERLAY"),
    go_content[1],
  },
  tabs = {{"Items", "[]TabItem", "b.tabs(id, e.Items, e.OnAdd != nil)"}, go_content[1]},
  selector = {{"Items", "[]SelectorItem", "b.selector(id, e.Items)"}},
  segmented = {{"Items", "[]SegmentedItem", "b.segmented(id, e.Items)"}},
  settingscard = {
    go_content[1],
    go_slot("DescriptionContent", "description", "XTK_SETTINGS_SLOT_DESCRIPTION"),
  },
  settingsexpander = {
    go_slot("Content", "content", "XTK_SETTINGS_SLOT_HEADER_CONTENT"),
    go_slot("DescriptionContent", "description", "XTK_SETTINGS_SLOT_DESCRIPTION"),
    go_slot("ItemsHeader", "items-header", "XTK_SETTINGS_SLOT_ITEMS_HEADER"),
    {"Items", "Elements", "b.attach(id, e.Items)"},
    go_slot("ItemsFooter", "items-footer", "XTK_SETTINGS_SLOT_ITEMS_FOOTER"),
  },
  tree = {{"Items", "[]TreeNode", "b.tree(id, e.Items)"},
    {"Item", "func(row int) Element", "b.rows(id, 0, e.Item, nil, nil)"}},
  list = go_rows(true, true), gridview = go_rows(true, true), listbox = go_rows(false, true),
  itemsview = go_rows(false, false), repeater = go_rows(false, false),
  combo = go_strings, suggest = go_strings, looping = go_strings, breadcrumb = go_strings,
  radiogroup = {{"Header", "string"}, {"Items", "[]string", "b.radios(id, e.Header, e.Items, e.Disabled)"}},
  menubar = {{"Items", "[]MenuBarItem", "b.menuBar(id, e.Items)"}},
  dropdown = go_menu, split = go_menu, togglesplit = go_menu, appbarbutton = go_menu,
  colheader = {{"Columns", "[]ColumnHeaderItem", "for _, c := range e.Columns {\n\t\tb.attach(id, c)\n\t}"}},
  calendar = {
    {"SelectedDates", "[]Date", function() return "b.dates(id, " .. go_c("XTK_PROP_SELECTED_DATES") .. ", e.SelectedDates)" end},
    {"BlackoutDates", "[]Date", function() return "b.dates(id, " .. go_c("XTK_PROP_BLACKOUT_DATES") .. ", e.BlackoutDates)" end},
    {"Densities", "[]CalendarDensity", "b.densities(id, e.Densities)"},
    {"OnVisibleRangeChange", "func(first, last Date) Msg", function()
      return "b.onDateRange(id, " .. go_c("XTK_EVENT_REALIZE") .. ", e.OnVisibleRangeChange)"
    end},
  },
  colorpicker = {
    {nil, nil, function() return "b.bool(id, " .. go_c("XTK_PROP_HAS_PREV_COLOR") .. ", e.PreviousColor != 0)" end},
  },
  rectangle = go_brushes, ellipse = go_brushes, line = go_brushes, polyline = go_brushes, polygon = go_brushes, path = go_brushes,
}

local go_part_props = set_of({
  "XTK_PROP_SHAPE_FILL", "XTK_PROP_SHAPE_STROKE", "XTK_PROP_SHAPE_FILL_GRAD", "XTK_PROP_SHAPE_STROKE_GRAD",
  "XTK_PROP_CANVAS_DL", "XTK_PROP_SELECTED_DATES", "XTK_PROP_BLACKOUT_DATES", "XTK_PROP_DENSITY_BARS",
})

local go_layout_fields = {
  {"XTK_PROP_WIDTH", "Width", "float64"}, {"XTK_PROP_HEIGHT", "Height", "float64"},
  {"XTK_PROP_GROW", "Grow", "float64"}, {"XTK_PROP_SHRINK", "Shrink", "float64"},
  {"XTK_PROP_ALIGN_SELF", "AlignSelf", "Align"}, {"XTK_PROP_MARGIN_LEFT", "Margin", "Insets"},
  {"XTK_PROP_TOOLTIP", "ToolTip", "string"}, {"XTK_PROP_LANG", "Language", "string"},
  {"XTK_PROP_TAB_STOP", "TabStop", "bool"}, {"XTK_PROP_TAB_INDEX", "TabIndex", "*int"},
  {"XTK_PROP_TAB_NAV", "TabNavigation", "TabNavigation"},
}

local go_inset_groups = {
  {"Padding", {"XTK_PROP_PADDING_LEFT", "XTK_PROP_PADDING_TOP", "XTK_PROP_PADDING_RIGHT", "XTK_PROP_PADDING_BOTTOM"}},
  {"NineGrid", {"XTK_PROP_NINE_GRID_LEFT", "XTK_PROP_NINE_GRID_TOP", "XTK_PROP_NINE_GRID_RIGHT", "XTK_PROP_NINE_GRID_BOTTOM"}},
}

local go_grouped = {}
for _, group in ipairs(go_inset_groups) do
  for i, id in ipairs(group[2]) do go_grouped[id] = {group = group, first = i == 1} end
end

local go_layout_ids = set_of({"XTK_PROP_MARGIN_TOP", "XTK_PROP_MARGIN_RIGHT", "XTK_PROP_MARGIN_BOTTOM"})
for _, f in ipairs(go_layout_fields) do go_layout_ids[f[1]] = true end

local go_pair_of = {}
for _, pair in ipairs(go.pairs) do
  go_pair_of[pair[1]] = {pair = pair, first = true}
  go_pair_of[pair[2]] = {pair = pair}
end

local go_used_enums = {}

local function go_key(control) return control.stack and control.stack.name or control.token end

local function go_events(control)
  local key, out = go_key(control), {}
  local dropped = set_of(go.drop_events[key])
  for _, def in ipairs(control_events(control)) do
    if not dropped[def.key] then
      local name = (go.control_events[key] or {})[def.key] or assert(go.events[def.key], def.key)
      local spec = (go_event_types[key] or {})[def.key] or go_event_kinds[def.key] or assert(go_payload[def.payload], def.key)
      out[#out + 1] = {def = def, name = name, type = spec[1], call = spec[2]}
    end
  end
  return out
end

local function go_controllers(control, id, events)
  if go_uncontrolled[id] then return {} end
  local out = {}
  local extra = (go.controlled[control.token] or {})[id]
  for _, ev in ipairs(events) do
    local hit = ev.def.key == extra
    for _, mirror in ipairs(ev.def.mirrors or {}) do hit = hit or mirror == id end
    if hit then out[#out + 1] = "e." .. ev.name .. " != nil" end
  end
  return out
end

local go_single = {
  list = "SelectionModeSingle", listbox = "SelectionModeSingle", gridview = "SelectionModeSingle",
  itemsview = "SelectionModeSingle", tree = "TreeSelectionModeSingle", calendar = "CalendarSelectionModeSingle",
}

local function go_condition(control, id, events)
  local list = go_controllers(control, id, events)
  if #list == 0 then return nil end
  local cond = table.concat(list, " || ")
  local single = go_single[control.token]
  if single and (id == "XTK_PROP_SELECTED_INDEX" or id == "XTK_PROP_DATE") then
    if #list > 1 then cond = "(" .. cond .. ")" end
    cond = cond .. " && (e.SelectionMode == 0 || e.SelectionMode == " .. single .. ")"
  end
  return cond
end

local go_send = {
  bool = "b.setBool(id, %s, %s)", i32 = "b.setInt(id, %s, %s)", f32 = "b.setF32(id, %s, %s)", f64 = "b.setF64(id, %s, %s)",
  color = "b.setColor(id, %s, %s)", string = "b.setStr(id, %s, %s)", date = "b.setInt(id, %s, %s.code())",
  time = "b.setInt(id, %s, %s.code())", selranges = "b.setSelRanges(id, %s, %s)",
}

local function go_prop(control, prop, events, preset)
  local id, key = prop[2], go_key(control)
  local field, sym = go_field(control, id), go_c(id)
  local value = "e." .. field
  local cond = go_condition(control, id, events)
  if id == "XTK_PROP_FILL" and preset[id] then
    if preset[id].value == "true" then return "NoFill", "bool", "b.setBool(id, " .. sym .. ", !e.NoFill)" end
    return "Fill", "bool", "b.setBool(id, " .. sym .. ", e.Fill)"
  end
  if go.flags[id] then
    return field, "bool", "if " .. value .. " {\n\t\tb.setEnum(id, " .. sym .. ", " .. go_c(go.flags[id]) .. ")\n\t}"
  end
  if prop.values then
    local ename = go_enum_name(prop.values)
    go_used_enums[prop.values] = true
    if preset[id] then
      return field, ename, "b.enumOr(id, " .. sym .. ", uint32(" .. value .. "), " .. go_c(preset[id].value) .. ")"
    end
    return field, ename, "b.enum(id, " .. sym .. ", uint32(" .. value .. "))"
  end
  if go_negated(control, id) then
    if go_sparse[id] then return field, "bool", "b.unset(id, " .. sym .. ", " .. value .. ")" end
    return field, "bool", "b.setBool(id, " .. sym .. ", !" .. value .. ")"
  end
  local kind = go.types[id] or prop[3]
  local spec = assert(go_scalar[kind], id .. " " .. kind)
  local pointer = set_of(go.pointers)[id] or set_of(go.control_pointers[key])[id]
  local typ = (pointer and "*" or "") .. spec[1]
  if pointer and kind == "f32" then return field, typ, "if " .. value .. " != nil {\n\t\tb.setF32(id, " .. sym .. ", *" .. value .. ")\n\t}" end
  if cond then
    return field, typ, "if " .. string.format(go_nonzero[kind], value) .. " || " .. cond .. " {\n\t\t"
      .. string.format(go_send[kind], sym, value) .. "\n\t}"
  end
  return field, typ, spec[2] .. "(id, " .. sym .. ", " .. value .. ")"
end

local function go_control(control)
  local key, name = go_key(control), go_control_name(control)
  local fields, body, seen = {}, {}, {}
  local function field(fname, typ)
    assert(not seen[fname], name .. ": field name collision: " .. fname)
    seen[fname] = true
    fields[#fields + 1] = "\t" .. fname .. " " .. typ
  end
  local events, preset, props = go_events(control), {}, all_props(control)
  for _, p in ipairs(presets(control)) do preset[p.id] = p end
  local have = {}
  for _, prop in ipairs(props) do have[prop[2]] = true end
  local dropped = set_of(go.control_drop[key])
  field("Key", "any")
  local ctype = go_c("XTK_CTRL_" .. (control.base_token or control.token):upper())
  add(body, "\tid := b.open(" .. ctype .. ", e.Key, e.Focus)")
  if control.stack then add(body, "\tb.setEnum(id, " .. go_c(control.stack.prop) .. ", " .. go_c(control.stack.value) .. ")") end
  local parts = {}
  local function part(p)
    if p[1] then field(p[1], p[2]) end
    if p[3] then parts[#parts + 1] = "\t" .. (type(p[3]) == "function" and p[3]() or p[3]) end
  end
  local primary = bindings.primary[control.token]
  local ordered = {}
  for _, prop in ipairs(props) do if prop[2] == primary or prop[2] == "XTK_PROP_TEXT" then ordered[#ordered + 1] = prop end end
  for _, prop in ipairs(props) do
    if prop[2] ~= primary and prop[2] ~= "XTK_PROP_TEXT" then ordered[#ordered + 1] = prop end
  end
  for _, p in ipairs(go_parts[key] or {}) do part(p) end
  for _, prop in ipairs(ordered) do
    local id = prop[2]
    local grouped, pair = go_grouped[id], go_pair_of[id]
    if go_layout_ids[id] or is_a11y(prop) or go_drop[id] or dropped[id] or go_part_props[id] then
    elseif grouped and have[grouped.group[2][1]] then
      if grouped.first then
        local value = "e." .. grouped.group[1]
        if set_of(go.control_pointers[key])[id] then
          field(grouped.group[1], "*Insets")
          add(body, "\tif " .. value .. " != nil {", "\t\tb.setInsets(id, " .. go_c(id) .. ", *" .. value .. ")", "\t}")
        else
          field(grouped.group[1], "Insets")
          add(body, "\tb.insets(id, " .. go_c(id) .. ", " .. value .. ")")
        end
        for _, other in ipairs(grouped.group[2]) do go_c(other) end
      end
    elseif pair then
      local kind = prop[3]
      field(go_field(control, id), go_scalar[kind][1])
      if pair.first then
        local lo, hi = pair.pair[1], pair.pair[2]
        local a, z = "e." .. go_field(control, lo), "e." .. go_field(control, hi)
        local set = {f32 = "b.setF32", f64 = "b.setF64", i32 = "b.setInt"}
        add(body, "\tif " .. a .. " != 0 || " .. z .. " != 0 {",
          "\t\t" .. set[kind] .. "(id, " .. go_c(lo) .. ", " .. a .. ")",
          "\t\t" .. set[kind] .. "(id, " .. go_c(hi) .. ", " .. z .. ")", "\t}")
      end
    else
      local fname, typ, code = go_prop(control, prop, events, preset)
      field(fname, typ)
      add(body, "\t" .. code)
    end
  end
  for _, ev in ipairs(events) do
    field(ev.name, ev.type)
    local sep = ev.call:sub(-2) == ", " and "" or "("
    add(body, "\t" .. ev.call .. sep .. "id, " .. go_c(ev.def.id) .. ", e." .. ev.name .. ")")
    if key == "itemsview" and ev.name == "OnInvoke" then
      add(body, "\tb.bool(id, " .. go_c("XTK_PROP_ITEM_INVOKED_ENABLED") .. ", e.OnInvoke != nil)")
    end
  end
  local layout = {}
  for _, f in ipairs(go_layout_fields) do
    if have[f[1]] then
      local fname = f[2]
      if f[1] == "XTK_PROP_TAB_STOP" and control.tabstop then fname = "NoTabStop" end
      field(fname, f[3])
      layout[#layout + 1] = fname .. ": e." .. fname
    end
  end
  field("Focus", "any")
  if has_a11y(control) then field("A11y", "*A11y") end
  field("Visual", "*Visual")
  field("Motion", "*Motion")
  field("Connected", "*Connected")
  local popup = key == "flyout" or key == "tooltip" or key == "teachtip"
  if not popup then
    field("Flyout", "*Flyout")
    field("ContextMenu", "Menu")
  end
  add(body, "\tb.layout(id, &layout{" .. table.concat(layout, ", ") .. "})")
  if has_a11y(control) then add(body, "\tb.a11y(id, e.A11y)") end
  for _, p in ipairs(parts) do add(body, p) end
  add(body, "\tb.extras(id, e.Visual, e.Motion, e.Connected, " .. (popup and "nil, nil)" or "e.Flyout, e.ContextMenu)"),
    key == "tooltip" and "\treturn b.tip(id, e.Target)" or "\treturn id")
  local lines = {"type " .. name .. " struct {"}
  for _, f in ipairs(fields) do add(lines, f) end
  add(lines, "}", "", "func (e " .. name .. ") element(b *builder) uint32 {")
  for _, l in ipairs(body) do add(lines, l) end
  add(lines, "}")
  return join(lines)
end

local function go_a11y()
  local fields, body = {}, {}
  local control = {token = "a11y"}
  for _, prop in ipairs(a11y_props()) do
    local id = prop[2]
    local name = go.negate[id] or go.fields[id] or go_words((id:gsub("^" .. bindings.a11y_prefix, "")))
    local typ, call
    if prop.values then
      go_used_enums[prop.values] = true
      typ, call = go_enum_name(prop.values), "b.enum(id, " .. go_c(id) .. ", uint32(a." .. name .. "))"
    elseif go.negate[id] then
      typ, call = "bool", "b.unset(id, " .. go_c(id) .. ", a." .. name .. ")"
    else
      local spec = go_scalar[prop[3]]
      typ, call = spec[1], spec[2] .. "(id, " .. go_c(id) .. ", a." .. name .. ")"
    end
    fields[#fields + 1] = "\t" .. name .. " " .. typ
    body[#body + 1] = "\t" .. call
  end
  return "type A11y struct {\n" .. join(fields) .. "\n}\n\nfunc (b *builder) a11y(id uint32, a *A11y) {\n\tif a == nil {\n\t\treturn\n\t}\n"
    .. join(body) .. "\n}"
end

local go_runtime_syms = {
  "XTK_CTRL_CONTAINER", "XTK_CTRL_TEXT", "XTK_CTRL_RADIO", "XTK_CTRL_MENUFLY", "XTK_CTRL_MENUITEM", "XTK_CTRL_NAVSLOT",
  "XTK_CTRL_LISTITEM", "XTK_CTRL_TREEITEM", "XTK_CTRL_GROUPHEADER", "XTK_CTRL_TREE", "XTK_PROP_TEXT", "XTK_PROP_ICON",
  "XTK_PROP_CHECKED", "XTK_PROP_MENU_ITEM_KIND", "XTK_PROP_GROUP_NAME", "XTK_PROP_ACCELERATOR_TEXT", "XTK_PROP_ENABLED",
  "XTK_PROP_FILL", "XTK_PROP_ORIENTATION", "XTK_PROP_NAV_SLOT", "XTK_PROP_ITEM_COUNT", "XTK_PROP_ITEM_HEIGHT",
  "XTK_PROP_REALIZED_FIRST", "XTK_PROP_CANVAS_DL", "XTK_PROP_ADD_VISIBLE", "XTK_PROP_DENSITY_BARS", "XTK_PROP_WIDTH",
  "XTK_PROP_HEIGHT", "XTK_PROP_GROW", "XTK_PROP_SHRINK", "XTK_PROP_ALIGN_SELF", "XTK_PROP_MARGIN_LEFT",
  "XTK_PROP_MARGIN_TOP", "XTK_PROP_MARGIN_RIGHT", "XTK_PROP_MARGIN_BOTTOM", "XTK_PROP_TOOLTIP", "XTK_PROP_LANG",
  "XTK_PROP_TAB_STOP", "XTK_PROP_TAB_INDEX", "XTK_PROP_TAB_NAV", "XTK_PROP_GROUPS", "XTK_PROP_STYLE_BG",
  "XTK_PROP_STYLE_BORDER", "XTK_PROP_STYLE_RADIUS", "XTK_PROP_STYLE_BORDER_W", "XTK_PROP_STYLE_OPACITY",
  "XTK_PROP_STYLE_TX", "XTK_PROP_STYLE_TY", "XTK_PROP_STYLE_SX", "XTK_PROP_STYLE_SY", "XTK_PROP_STYLE_ROTATION",
  "XTK_PROP_MOTION_IMPLICIT", "XTK_PROP_MOTION_ENTER_EXIT", "XTK_PROP_CONNECTED_KEY", "XTK_PROP_CONNECTED_CONFIG",
  "XTK_PROP_CONNECTED_COORD", "XTK_EVENT_INVOKE", "XTK_EVENT_CHANGE_BOOL", "XTK_EVENT_REALIZE",
}

local function load_c_enums()
  local root = path.join(os.scriptdir(), "..")
  local files = {}
  for _, dir in ipairs({path.join(root, "include", "xtk"), path.join(root, "..", "xent-core", "include", "xent")}) do
    for _, f in ipairs(os.files(path.join(dir, "*.h"))) do files[#files + 1] = f end
  end
  table.sort(files)
  local consts = {}
  local function eval_expr(rhs)
    rhs = rhs:gsub("^%s+", ""):gsub("%s+$", "")
    while rhs:sub(1, 1) == "(" and rhs:sub(-1) == ")" do
      local inner = rhs:sub(2, -2)
      local depth, ok = 0, true
      for i = 1, #inner do
        local ch = inner:sub(i, i)
        if ch == "(" then depth = depth + 1 elseif ch == ")" then depth = depth - 1 end
        if depth < 0 then ok = false break end
      end
      if not ok or depth ~= 0 then break end
      rhs = inner:gsub("^%s+", ""):gsub("%s+$", "")
    end
    if rhs == "" then return nil end
    local l, r = rhs:match("^(.-)%s*|%s*(.-)$")
    if l then
      local a, b = eval_expr(l), eval_expr(r)
      if a and b then return a + b - (a & b) end
    end
    local lhs, op, tail = rhs:match("^(.-)%s*([%+%-])%s*(.-)$")
    if lhs and not rhs:find("<<") then
      local a, b = eval_expr(lhs), eval_expr(tail)
      if a and b then return op == "+" and (a + b) or (a - b) end
    end
    local base, shift = rhs:match("^(%d+)[uUlL]*%s*<<%s*(%d+)[uUlL]*$")
    if base and shift then return tonumber(base) * (2 ^ tonumber(shift)) end
    local hex = rhs:match("^(0[xX][0-9a-fA-F]+)[uUlL]*$")
    if hex then return tonumber(hex) end
    local dec = rhs:match("^(-?%d+)[uUlL]*$")
    if dec then return tonumber(dec) end
    return consts[rhs]
  end
  for _, f in ipairs(files) do
    local txt = io.readfile(f):gsub("/%*.-%*/", " "):gsub("//[^\n]*", " ")
    for body in txt:gmatch("enum%s*[%w_]*%s*%b{}") do
      local inner = body:sub(body:find("{") + 1, -2)
      local cur = 0
      for item in inner:gmatch("([^,]+)") do
        local name, rhs = item:match("^%s*([%w_]+)%s*=%s*(.-)%s*$")
        if not name then
          name = item:match("^%s*([%w_]+)%s*$")
          rhs = nil
        end
        if name and name ~= "" then
          if rhs then cur = assert(eval_expr(rhs), "bad enum expr: " .. name .. " = " .. rhs) end
          consts[name] = cur
          cur = cur + 1
        end
      end
    end
  end
  return consts
end

local function go_consts_block(consts)
  local syms = {}
  for sym in pairs(go_c_used) do syms[#syms + 1] = sym end
  table.sort(syms)
  local lines = {"const ("}
  for _, sym in ipairs(syms) do
    local val = assert(consts[sym], "missing C enum constant for Go: " .. sym)
    add(lines, string.format("\tc%s uint32 = %d", sym, val))
  end
  add(lines, ")")
  return join(lines)
end

local function go_gen()
  go_c_used, go_used_enums = {}, {}
  for _, sym in ipairs(go_runtime_syms) do go_c(sym) end
  for _, name in ipairs(go.extra_enums) do go_used_enums[name] = true end
  local controls = {}
  for _, control in ipairs(stack_controls()) do controls[#controls + 1] = control end
  for _, control in ipairs(catalog.public) do
    if not go_hidden[control.token] then controls[#controls + 1] = control end
  end
  local body, names = {}, {}
  add(body, "", go_a11y())
  for _, control in ipairs(controls) do
    local name = go_control_name(control)
    assert(not names[name], "control name collision: " .. name)
    names[name] = true
    add(body, "", go_control(control))
  end
  local enums = {}
  for _, c_name in ipairs(sorted_enums()) do
    if go_used_enums[c_name] then
      local name = go_enum_name(c_name)
      assert(not names[name], "enum name collision: " .. name)
      names[name] = true
      add(enums, "", go_enum(c_name))
    end
  end
  local chunks = {
    "// Code generated by xmake gen-bindings go; DO NOT EDIT.", "", "package xent", "", "import (", '\t"time"', ")", "",
    go_consts_block(load_c_enums()),
  }
  for _, chunk in ipairs(enums) do chunks[#chunks + 1] = chunk end
  for _, chunk in ipairs(body) do chunks[#chunks + 1] = chunk end
  add(chunks, "")
  return join(chunks)
end

local function enum_types() return table.concat(sorted_enums(), "|") end

local backends = {rust = rust, zig = zig, go = go_gen, ["enum-types"] = enum_types}
local directory_backends = {cython = cython, haskell = haskell}

function main(lang, out)
  if directory_backends[lang] then
    directory_backends[lang](assert(out, "usage: xmake gen-bindings cython|haskell <directory>"))
    print("generated " .. lang .. " bindings for " .. #catalog.public .. " controls: " .. path.absolute(out))
    return
  end
  local backend = assert(backends[lang], "unknown binding language: " .. tostring(lang))
  local text = backend()
  if not out then
    io.write(text)
    return
  end
  io.writefile(out, text)
  print("generated " .. lang .. " bindings for " .. #catalog.public .. " controls: " .. path.absolute(out))
end

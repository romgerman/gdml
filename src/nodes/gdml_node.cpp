#include "gdml_node.h"

#include "gdml_script.h"
#include "render/gdml_renderer.h"

#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/script_language.hpp>
#include <godot_cpp/classes/script.hpp>

using namespace godot;

namespace gdml {

void GDMLNode::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_markup", "p_markup"), &GDMLNode::set_markup);
	ClassDB::bind_method(D_METHOD("get_markup"), &GDMLNode::get_markup);

	ADD_PROPERTY(
		PropertyInfo(Variant::OBJECT, "markup", PROPERTY_HINT_RESOURCE_TYPE, GdmlScript::get_class_static()),
		"set_markup",
		"get_markup"
	);

	ClassDB::bind_method(D_METHOD("set_render_in_editor", "p_enabled"), &GDMLNode::set_render_in_editor);
	ClassDB::bind_method(D_METHOD("get_render_in_editor"), &GDMLNode::get_render_in_editor);

	ADD_PROPERTY(
		PropertyInfo(Variant::BOOL, "render_in_editor"),
		"set_render_in_editor",
		"get_render_in_editor"
	);

	ClassDB::bind_method(D_METHOD("set_is_nodes_preview_enabled", "p_enabled"), &GDMLNode::set_is_nodes_preview_enabled);
	ClassDB::bind_method(D_METHOD("get_is_nodes_preview_enabled"), &GDMLNode::get_is_nodes_preview_enabled);

	ADD_PROPERTY(
		PropertyInfo(Variant::BOOL, "is_nodes_preview_enabled"),
		"set_is_nodes_preview_enabled",
		"get_is_nodes_preview_enabled"
	);

	ClassDB::bind_method(D_METHOD("get_variable", "name"), &GDMLNode::get_variable);
	ClassDB::bind_method(D_METHOD("get_variable_value", "name"), &GDMLNode::get_variable_value);
	ClassDB::bind_method(D_METHOD("set_variable_value", "name", "value"), &GDMLNode::set_variable_value);

	ClassDB::bind_method(D_METHOD("connect_signal", "name", "callable", "flags"), &GDMLNode::connect_signal, DEFVAL(0));

	ClassDB::bind_method(D_METHOD("use_effect", "fn"), &GDMLNode::use_effect);
}

GDMLNode::GDMLNode() {
	_renderer = Ref<gdml::GDMLRenderer>(memnew(gdml::GDMLRenderer));
}

GDMLNode::~GDMLNode() {
}

void GDMLNode::_notification(int p_what) {
	switch (p_what)
	{
	case NOTIFICATION_POST_ENTER_TREE: {
		if (Engine::get_singleton()->is_editor_hint()) {
			if (m_render_in_editor) {
				render_in_editor();
			}
		} else {
			render_in_game();
		}
	} break;
	case NOTIFICATION_EDITOR_PRE_SAVE: {
		if (!_renderer_result.is_null()) {
			for (Variant item : _renderer_result->get_root()->get_children()) {
				Node *node = cast_to<Node>(item);
				if (!temp_owner) {
					temp_owner = node->get_owner();
				}
				node->set_owner(nullptr);
			}
		}
	} break;
	case NOTIFICATION_EDITOR_POST_SAVE: {
		if (!_renderer_result.is_null()) {
			for (Variant item : _renderer_result->get_root()->get_children()) {
				Node *node = cast_to<Node>(item);
				if (temp_owner) {
					node->set_owner(temp_owner);
				}
			}
			temp_owner = nullptr;
		}
	} break;
	}
}

void GDMLNode::render_in_editor() {
	if (_markup.is_valid()) {
		_renderer_result = _renderer->render_markup(this, _markup.ptr());
		_renderer_result->attach(m_nodes_preview_enabled);
		if (m_nodes_preview_enabled) {
			for (Variant item : _renderer_result->get_root()->get_children()) {
				Node *node = cast_to<Node>(item);
				node->set_process_mode(Node::ProcessMode::PROCESS_MODE_DISABLED);
			}
		}
	}
}

void GDMLNode::render_in_game() {
	if (_markup.is_valid()) {
		Array variables;
		if (get_script()) {
			for (godot::Dictionary prop_info : get_property_list()) {
				if (prop_info["class_name"] == StringName("GDMLAtom")) {
					variables.push_back(get(prop_info["name"]));
				}
			}
		}
		_renderer_result = _renderer->render_markup(this, _markup.ptr(), variables);
		_renderer_result->attach(true);
	}
}

void GDMLNode::on_markup_changed() {
	if (Engine::get_singleton()->is_editor_hint()) {
		render_in_editor();
	}
}

void GDMLNode::set_markup(const Ref<GdmlScript> &p_markup) {
	_markup = p_markup;
	_markup->connect("changed", callable_mp(this, &GDMLNode::on_markup_changed));
}

Ref<GdmlScript> GDMLNode::get_markup() {
	return _markup;
}

void GDMLNode::set_render_in_editor(bool p_enabled) {
	m_render_in_editor = p_enabled;
}

bool GDMLNode::get_render_in_editor() {
	return m_render_in_editor;
}

void GDMLNode::set_is_nodes_preview_enabled(bool p_enabled) {
	m_nodes_preview_enabled = p_enabled;
}

bool GDMLNode::get_is_nodes_preview_enabled() {
	return m_nodes_preview_enabled;
}

Ref<reactive::GDMLAtom> GDMLNode::get_variable(String p_name) {
	return _renderer_result->get_variable(p_name);
}

Variant GDMLNode::get_variable_value(String p_name) {
	return _renderer_result->get_variable(p_name)->get_value();
}

void GDMLNode::set_variable_value(String p_name, Variant value) {
	_renderer_result->get_variable(p_name)->set_value(value);
}

godot::Error GDMLNode::connect_signal(godot::String p_signal_name, godot::Callable p_callable, uint32_t p_flags) {
	return _renderer_result->connect_signal(p_signal_name, p_callable, p_flags);
}

void GDMLNode::use_effect(Callable p_fn) {

}

}

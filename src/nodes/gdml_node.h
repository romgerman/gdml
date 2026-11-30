#pragma once

#include <godot_cpp/classes/control.hpp>

#include "gdml_atom.h"

namespace gdml {

class GDMLRenderer;
class GDMLResult;
class GdmlScript;

class GDMLNode : public godot::Control {
	GDCLASS(GDMLNode, godot::Control)

private:
	godot::Ref<GdmlScript> _markup;
	godot::Ref<GDMLRenderer> _renderer;
	godot::Ref<GDMLResult> _renderer_result;
	bool m_render_in_editor = true;
	bool m_nodes_preview_enabled = false;
	godot::Node *temp_owner = nullptr;

	void render_in_editor();
	void render_in_game();

protected:
	static void _bind_methods();

public:
	GDMLNode();
	~GDMLNode();

	void _notification(int p_what);
	
	void on_markup_changed();

	// API

	void set_markup(const godot::Ref<GdmlScript> &p_markup);
	godot::Ref<GdmlScript> get_markup();

	void set_render_in_editor(bool p_enabled);
	bool get_render_in_editor();

	void set_is_nodes_preview_enabled(bool p_enabled);
	bool get_is_nodes_preview_enabled();

	godot::Ref<reactive::GDMLAtom> get_variable(godot::String p_name);
	godot::Variant get_variable_value(godot::String p_name);
	void set_variable_value(godot::String p_name, godot::Variant value);

	godot::Error connect_signal(godot::String p_signal_name, godot::Callable p_callable, uint32_t p_flags = 0U);

	void use_effect(godot::Callable p_fn);
};

}

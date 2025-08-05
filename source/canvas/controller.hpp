#pragma once

#include <QtCore/QObject>
#include <QtGui/QColor>

#include <memory>

#include "core/tool.hpp"
#include "canvas/document.hpp"

namespace sprite_maker
{

class canvas_view_t;

class canvas_controller_t : public QObject
{
	Q_OBJECT

public:
	explicit canvas_controller_t(QObject *parent,
	                             std::shared_ptr<canvas_document_t> &document);
	void
	set_view(canvas_view_t *view);
public slots:
	void
	on_foreground_colour_changed(const QColor &colour); // receive from controls_panel_t

	void
	on_background_colour_changed(const QColor &colour); // receive from controls_panel_t

	void
	on_tool_selected(tool_t *tool);

	void
	on_tool_action_begin(const sprite_maker::tool_action_kind_t kind,
	                     const QPoint image_pos);

	void
	on_tool_action_update(const QPoint image_pos, const bool should_reset);

	void
	on_tool_action_end();

	void
	on_undo_command();

	void
	on_redo_command();

	void
	on_layer_added(std::string_view name);

	void
	on_layer_deleted(std::size_t index);

	void
	on_layer_renamed(std::size_t index, std::string_view name);

	void
	on_layer_moved(std::size_t from, std::size_t to);

	void
	on_layers_selected(std::vector<std::size_t> indices);

	void
	on_layer_visibility_changed(std::size_t index, bool x); 

	void
	on_layer_activity_changed(std::size_t index, bool x);
signals:
	void
	document_changed();

	void
	tool_changed(tool_t *tool);

	void
	foreground_colour_changed(const QColor &colour); // send to tool_t

	void
	background_colour_changed(const QColor &colour); // send to tool_t

	void
	create_new_layer(std::shared_ptr<layer_t> layer);

	void
	refresh_previews();

	void
	new_options(QWidget *options);
private:
	std::shared_ptr<canvas_document_t> document_ {};
	
	canvas_view_t *view_ {};
	tool_t *active_tool_ {};

	QColor foreground_colour_ { Qt::black };
	QColor background_colour_ { Qt::white };

	command_stack_t command_stack_;
};

} // namespace sprite_maker

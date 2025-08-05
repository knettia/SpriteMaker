#include "canvas/controller.hpp"
#include "canvas/view.hpp"


namespace sprite_maker
{

canvas_controller_t::canvas_controller_t(QObject *parent,
                                         std::shared_ptr<canvas_document_t> &document)
:
	QObject(parent),
	document_(document)
{
	// initialise default tool
	// active_tool_ = new pencil_tool_t();
	// active_tool_->set_layers(document_->selected_layers());

	// QObject::connect(this, &canvas_controller_t::foreground_colour_changed, active_tool_, &tool_t::on_foreground_colour_changed);
	// QObject::connect(this, &canvas_controller_t::background_colour_changed, active_tool_, &tool_t::on_background_colour_changed);

	// emit this->new_options(active_tool_->get_options());
 
	emit this->refresh_previews();
}

void
canvas_controller_t::set_view(canvas_view_t *view)
{
	this->view_ = view;
}

void
canvas_controller_t::on_foreground_colour_changed(const QColor &colour)
{
	this->foreground_colour_ = colour;

	emit foreground_colour_changed(this->foreground_colour_);
}

void
canvas_controller_t::on_background_colour_changed(const QColor &colour)
{
	this->background_colour_ = colour;

	emit background_colour_changed(this->background_colour_);
}

void
canvas_controller_t::on_tool_selected(tool_t *tool)
{
	this->active_tool_ = tool;

	if (this->active_tool_ and this->document_)
	{
		this->active_tool_->set_layers(this->document_->selected_layers());

		QObject::connect(this, &canvas_controller_t::foreground_colour_changed, active_tool_, &tool_t::on_foreground_colour_changed);
		QObject::connect(this, &canvas_controller_t::background_colour_changed, active_tool_, &tool_t::on_background_colour_changed);

		QObject::connect(this->view_, &canvas_view_t::outline_data_request, active_tool_, &tool_t::on_outline_data_request);
		QObject::connect(active_tool_, &tool_t::new_outline_data, this->view_, &canvas_view_t::on_new_outline_data);

		emit this->new_options(active_tool_->get_options());
	}

	emit tool_changed(tool);
}

void
canvas_controller_t::on_tool_action_begin(const sprite_maker::tool_action_kind_t kind,
                                          const QPoint image_pos)
{
	auto tool = this->active_tool_;

	if (tool)
	{
		tool->action_began(kind, image_pos);

		emit this->refresh_previews();
	}
}

void
canvas_controller_t::on_tool_action_update(const QPoint image_pos, const bool should_reset)
{
	auto tool = this->active_tool_;

	if (tool)
	{
		tool->action_update(image_pos, should_reset);

		emit this->refresh_previews();
	}
}

void
canvas_controller_t::on_tool_action_end()
{
	auto tool = this->active_tool_;

	if (tool)
	{
		this->command_stack_.append(tool->action_ended());

		emit this->refresh_previews();
	}
}

void
canvas_controller_t::on_undo_command()
{
	if (this->command_stack_.can_undo())
	{
		this->command_stack_.undo();
		emit this->refresh_previews();
	}
	else QApplication::beep();
}

void
canvas_controller_t::on_redo_command()
{
	if (this->command_stack_.can_redo())
	{
		this->command_stack_.redo();
		emit this->refresh_previews();
	}
	else QApplication::beep();
}

void
canvas_controller_t::on_layer_added(std::string_view name)
{
	if (!this->document_) return;

	std::size_t w = this->document_->width();
	std::size_t h = this->document_->height();

	auto new_layer = std::make_shared<layer_t>(w, h, name);
	this->document_->add_layer(new_layer);
	this->active_tool_->set_layers(this->document_->selected_layers());

	emit this->create_new_layer(new_layer);
}

void
canvas_controller_t::on_layer_deleted(std::size_t index)
{
	if (!this->document_) return;

	this->document_->remove_layer(index);

	emit this->refresh_previews();
}

void
canvas_controller_t::on_layer_renamed(std::size_t index, std::string_view new_name)
{
	if (!this->document_) return;

	this->document_->rename_layer(index, new_name);
}

void
canvas_controller_t::on_layer_moved(std::size_t index, std::size_t new_index)
{
	if (!this->document_) return;

	this->document_->move_layer(index, new_index);

	emit this->refresh_previews();
}

void
canvas_controller_t::on_layers_selected(std::vector<std::size_t> indices)
{
	if (!this->document_) return;

	this->document_->select_layers(indices);

	this->active_tool_->set_layers(this->document_->selected_layers());
}

void
canvas_controller_t::on_layer_visibility_changed(std::size_t index, bool x)
{
	if (!this->document_) return;

	auto layers = this->document_->layers();

	if (index >= 0 and static_cast<std::size_t>(index) < layers.size())
	{
		layers[index]->set_visible(x);
		this->view_->update_texture();
	}

	emit this->refresh_previews();
}

void
canvas_controller_t::on_layer_activity_changed(std::size_t index, bool x)
{
	if (!this->document_) return;

	auto &layers = this->document_->layers();

	if (index >= 0 and static_cast<std::size_t>(index) < layers.size())
	{
		layers[index]->set_active(x);
		this->view_->update_texture();
	}

	emit this->refresh_previews();
}

} // namespace sprite_maker

#pragma once

#include <QWidget>
#include <QtCore/QPoint>
#include <QtCore/QObject>

#include "core/command.hpp"
#include "core/layer.hpp"

namespace sprite_maker
{

enum tool_action_kind_t
{
	LeftClick,
	RightClick
};

class tool_t : public QWidget
{
	Q_OBJECT
protected:
	std::vector<std::shared_ptr<layer_t>> layers_;
public:
	tool_t();

	virtual void
	action_began(const tool_action_kind_t kind, const QPoint image_pos) = 0;

	virtual void
	action_update(const QPoint image_pos, const bool should_reset) = 0;

	[[nodiscard]]
	virtual std::shared_ptr<command_t>
	action_ended() = 0;

	virtual QWidget *
	get_options() = 0;
	
	void
	set_layers(std::vector<std::shared_ptr<layer_t>> layers);
public slots:
	virtual void
	on_foreground_colour_changed(const QColor &colour) = 0; // receive from controls_panel_t

	virtual void
	on_background_colour_changed(const QColor &colour) = 0; // receive from controls_panel_t

	virtual void
	on_outline_data_request(const QPoint position) = 0;
signals:
	void
	new_outline_data(const QImage mask);
};

} // namespace sprite_maker

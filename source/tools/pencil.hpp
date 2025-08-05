#pragma once

#include <optional>

#include <QtCore/QObject>
#include <QtGui/QColor>

#include <QLabel>
#include <QSlider>
#include <QComboBox>
#include <QCheckBox>
#include <QBoxLayout>

#include "core/tool.hpp"

namespace sprite_maker
{

class pencil_tool_t : public tool_t
{
private:
	QWidget *options;

	QComboBox *shape_combo_;
	QSlider *radius_slider_;
	QSlider *opacity_slider_;
	QCheckBox *connect_checkbox_;

	std::shared_ptr<command_t> active_command_;
	tool_action_kind_t active_kind_;
	std::optional<QPoint> last_point_;

	QColor foreground_colour_;
	QColor background_colour_;
public:
	pencil_tool_t();

	void
	action_began(const tool_action_kind_t kind, const QPoint image_pos) override;

	void
	action_update(const QPoint image_pos, const bool should_reset) override;

	[[nodiscard]] std::shared_ptr<command_t>
	action_ended() override;

	QWidget *
	get_options() override;

public slots:
	void
	on_foreground_colour_changed(const QColor &colour) override; // receive from controls_panel_t

	void
	on_background_colour_changed(const QColor &colour) override; // receive from controls_panel_t

	void
	on_outline_data_request(const QPoint position) override;
};

} // namespace sprite_maker

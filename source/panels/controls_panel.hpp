#pragma once

#include <QWidget>
#include <QPushButton>
#include <QComboBox>
#include <QLabel>

namespace sprite_maker
{

class controls_panel_t : public QWidget
{
	Q_OBJECT

public:
	explicit controls_panel_t(QWidget *parent = nullptr);

	[[nodiscard]]
	QComboBox *
	get_pan_mode_box() const;

	[[nodiscard]]
	QColor
	get_foreground_colour() const;

	[[nodiscard]]
	QColor
	get_background_colour() const;

signals:
	void
	foreground_colour_changed(const QColor &colour);

	void
	background_colour_changed(const QColor &colour);

	void
	undo_command();

	void
	redo_command();

private slots:
	void
	select_foreground_colour();

	void
	select_background_colour();

	void
	swap_colours();

private:
	QLabel *pan_mode_label_ {};
	QComboBox *pan_mode_box_ {};

	QPushButton *foreground_button_ {};
	QPushButton *background_button_ {};
	QPushButton *swap_button_ {};

	QPushButton *undo_button_ {};
	QPushButton *redo_button_ {};

	QColor foreground_colour_ { Qt::black };
	QColor background_colour_ { Qt::white };

	void
	update_colour_buttons();
};

} // namespace sprite_maker

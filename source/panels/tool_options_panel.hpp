#pragma once

#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QScrollArea>
#include <QLabel>
#include <QCheckBox>

#include <QtCore/QEvent>
#include <QMouseEvent>
#include <QApplication>
#include <QListWidget>

namespace sprite_maker
{

class tool_options_panel_t : public QWidget
{
	Q_OBJECT
private:
	QVBoxLayout *layout_;
	QWidget *current_options;
public:
	explicit tool_options_panel_t(QWidget *parent);
public slots:
	void
	on_new_options(QWidget *options);
};

} // namespace sprite_maker

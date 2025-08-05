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

#include "core/layer.hpp"

namespace sprite_maker
{

class layer_click_filter_t : public QObject
{
	Q_OBJECT

public:
	layer_click_filter_t(QObject *parent, std::size_t index)
		: QObject(parent), _index(index)
	{
	}

signals:
	void clicked(std::size_t index);

protected:
	bool eventFilter(QObject *watched, QEvent *event) override
	{
		if (event->type() == QEvent::MouseButtonPress)
		{
			emit clicked(_index);
			return true;
		}
		return QObject::eventFilter(watched, event);
	}

private:
	std::size_t _index;
};


class layers_panel_t : public QWidget
{
	Q_OBJECT
private:
	struct layer_widget_t
	{
		QWidget *container;
		QListWidgetItem *list_item;
		QCheckBox *visible_checkbox;
		QCheckBox *active_checkbox;
		QLabel *image_label;
		QLabel *name_label;
		QPushButton *rename_button;
		QPushButton *delete_button;

		// metadata
		std::shared_ptr<layer_t> layer;
		std::size_t index;
	};

	[[nodiscard]]
	std::shared_ptr<layer_widget_t>
	create_layer_widget(std::string_view name, std::size_t index,
	                    std::shared_ptr<layer_t> layer);

	[[nodiscard]]
	QPixmap
	generate_preview_image(std::shared_ptr<layer_t> layer) const;

	QVBoxLayout *main_layout;
	QVBoxLayout *layers_layout;

	QPushButton *add_layer_button;
	QListWidget *layer_list;

	std::vector<std::shared_ptr<layer_widget_t>> layer_widgets_;
public:
	explicit layers_panel_t(QWidget *parent,
	                        std::vector<std::shared_ptr<layer_t>> const &layers);

signals:
	void
	layer_added(std::string_view name);

	void
	layer_deleted(std::size_t index);

	void
	layer_renamed(std::size_t index, std::string_view new_name);

	void
	layer_moved(std::size_t from, std::size_t to);

	void
	layers_selected(std::vector<std::size_t> indices);

	void
	layer_visibility_changed(std::size_t index, bool x); 

	void
	layer_activity_changed(std::size_t index, bool x);

public slots:
	void
	on_create_new_layer(std::shared_ptr<layer_t> layer);
	
	void
	on_refresh_previews();
};

} // namespace sprite_maker

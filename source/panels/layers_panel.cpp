#include "panels/layers_panel.hpp"

#include <QHBoxLayout>
#include <QInputDialog>
#include <QMessageBox>
#include <QDrag>
#include <QMimeData>

namespace sprite_maker
{

std::shared_ptr<layers_panel_t::layer_widget_t>
layers_panel_t::create_layer_widget(std::string_view name, std::size_t index,
                                    std::shared_ptr<layer_t> layer)
{
	auto layer_container = new QWidget(this);
	layer_container->setMaximumHeight(50);

	auto item = new QListWidgetItem();
	item->setSizeHint(layer_container->sizeHint());

	auto h_layout = new QHBoxLayout(layer_container);
	
	auto visible_checkbox = new QCheckBox(layer_container);
	visible_checkbox->setChecked(layer->visible());
	visible_checkbox->setToolTip("Toggle visibility");
	
	auto active_checkbox = new QCheckBox(layer_container);
	active_checkbox->setChecked(layer->active());
	active_checkbox->setToolTip("Toggle active status");

	auto image_label = new QLabel(layer_container);
	image_label->setPixmap(this->generate_preview_image(layer));
	image_label->setScaledContents(true);
	image_label->setMaximumSize(32, 32);
	image_label->setStyleSheet("border: 2px solid gray;");

	auto name_label = new QLabel(QString::fromStdString(name.data()), layer_container);
	name_label->setCursor(Qt::PointingHandCursor);
	name_label->setStyleSheet("QLabel:hover { text-decoration: underline; }");

	auto rename_button = new QPushButton("R", layer_container);
	auto delete_button = new QPushButton("X", layer_container);

	rename_button->setFixedSize(16, 16);
	delete_button->setFixedSize(16, 16);

	h_layout->addWidget(visible_checkbox, 0);
	h_layout->addWidget(active_checkbox, 0);
	h_layout->addWidget(image_label, 0);
	h_layout->addWidget(name_label, 1);
	h_layout->addWidget(rename_button, 0);
	h_layout->addWidget(delete_button, 0);

	auto lw = std::make_shared<layer_widget_t>();
	lw->list_item = item;
	lw->container = layer_container;
	lw->visible_checkbox = visible_checkbox;
	lw->active_checkbox = active_checkbox;
	lw->image_label = image_label;
	lw->name_label = name_label;
	lw->rename_button = rename_button;
	lw->delete_button = delete_button;

	lw->index = index;
	lw->layer = layer;

	connect(visible_checkbox, &QCheckBox::toggled, this, [this, lw](bool checked)
	{
		emit layer_visibility_changed(lw->index, checked);
	});

	connect(active_checkbox, &QCheckBox::toggled, this, [this, lw](bool checked)
	{
		emit layer_activity_changed(lw->index, checked);
	});

	connect(rename_button, &QPushButton::clicked, this, [this, lw]()
	{
		bool ok = false;
		auto current_name = lw->name_label->text();

		auto text =
		QInputDialog::getText(this, "Rename Layer",
		                      "New name:", QLineEdit::Normal,
		                      current_name, &ok);

		if (ok && !text.isEmpty())
		{
			lw->name_label->setText(text);
			emit layer_renamed(lw->index, text.toStdString());
		}
	});

	connect(delete_button, &QPushButton::clicked, this, [this, lw]()
	{
		auto result =
		QMessageBox::question(this, "Delete Layer",
		                      "Are you sure you want to delete this layer?");

		if (result == QMessageBox::StandardButton::Yes)
		{
			this->layer_list->removeItemWidget(lw->list_item);

			delete lw->list_item;
			delete lw->container;

			if (lw->index < this->layer_widgets_.size()) this->layer_widgets_.erase(this->layer_widgets_.begin() + lw->index);

			emit layer_deleted(lw->index);

			std::size_t i { 0 };
			for (auto lw : this->layer_widgets_)
			{
				lw->index= i;
				++i;
			}	
		}
	});

	return lw;
}

layers_panel_t::layers_panel_t(QWidget *parent,
                               std::vector<std::shared_ptr<layer_t>> const &layers)
:
	QWidget(parent),
	layer_widgets_(),
	main_layout(new QVBoxLayout(this)),
	layers_layout(new QVBoxLayout()),
	add_layer_button(new QPushButton("Add Layer", this))
{
	setAcceptDrops(true);

	this->layer_list = new QListWidget(this);

	this->layer_list->setSelectionMode(QAbstractItemView::ContiguousSelection);
	this->layer_list->setFocusPolicy(Qt::ClickFocus);
	this->layer_list->setDragDropMode(QAbstractItemView::DragDropMode::DragDrop);
	this->layer_list->setDefaultDropAction(Qt::MoveAction);
	this->layer_list->setDragEnabled(true);
	this->layer_list->setDropIndicatorShown(false);

	this->main_layout->addWidget(this->layer_list);

	main_layout->addWidget(add_layer_button);

	std::size_t i { 0 };
	for (auto layer : layers)
	{
		auto lw =
		this->create_layer_widget(layer->name(), i,
		                          layer);

		lw->list_item = new QListWidgetItem();
		lw->list_item->setSizeHint(lw->container->sizeHint());

		this->layer_list->insertItem(i, lw->list_item);
		this->layer_list->setItemWidget(lw->list_item, lw->container);

		this->layer_widgets_.push_back(lw);

		++i;
	}

	connect(add_layer_button, &QPushButton::clicked, this, [this]()
	{
		bool ok = false;

		auto new_layer_name = std::string("Layer ") + std::to_string(this->layer_list->count());

		auto text =
		QInputDialog::getText(this, "Add Layer",
		                      "Layer name:", QLineEdit::Normal,
		                      new_layer_name.data(), &ok);

		if (ok && !text.isEmpty()) emit layer_added(text.toStdString());
	});

	connect(this->layer_list->model(), &QAbstractItemModel::rowsMoved,
        this, [this](const QModelIndex &, int start, int end,
                     const QModelIndex &, int destination_row)
	{
		auto to_index = static_cast<std::size_t>(destination_row);

		if (start < destination_row) --to_index;

		if (start >= this->layer_widgets_.size() or to_index >= this->layer_widgets_.size() or start == to_index) return;
		
		auto lw_moved = this->layer_widgets_.at(start);
		this->layer_widgets_.erase(this->layer_widgets_.begin() + start);
		this->layer_widgets_.insert(this->layer_widgets_.begin() + to_index, lw_moved);

		std::size_t i { 0 };
		for (auto lw : this->layer_widgets_)
		{
			lw->index= i;
			++i;
		}
		
		emit layer_moved(static_cast<std::size_t>(start), to_index);
	});

	connect(this->layer_list, &QListWidget::itemSelectionChanged,
        this, [this]()
	{
		auto selected_items = this->layer_list->selectedItems();

		auto selected_indices = std::vector<std::size_t>();

		for (auto item : selected_items)
		{
			auto index = static_cast<std::size_t>(this->layer_list->row(item));

			selected_indices.push_back(index);
		}

		emit layers_selected(selected_indices);
	});
}

QPixmap
layers_panel_t::generate_preview_image(std::shared_ptr<layer_t> layer) const
{
	QImage img(reinterpret_cast<const uchar *>(layer->pixels()),
	           256, 256, QImage::Format_ARGB32);
	
	return QPixmap::fromImage(img);
}

void
layers_panel_t::on_refresh_previews()
{
	for (auto lw : this->layer_widgets_)
	{
		lw->image_label->setPixmap(generate_preview_image(lw->layer));
	}
}

void
layers_panel_t::on_create_new_layer(std::shared_ptr<layer_t> layer)
{
	auto lw =
	this->create_layer_widget(layer->name(),
	                          this->layer_list->count(), layer);
	
	lw->list_item = new QListWidgetItem();
	lw->list_item->setSizeHint(lw->container->sizeHint());

	this->layer_list->insertItem(this->layer_list->count(), lw->list_item);
	this->layer_list->setItemWidget(lw->list_item, lw->container);

	this->layer_widgets_.push_back(lw);
}

} // namespace sprite_maker

#include "panels/controls_panel.hpp"

#include <QHBoxLayout>
#include <QColorDialog>

namespace sprite_maker
{

controls_panel_t::controls_panel_t(QWidget *parent)
: QWidget(parent)
{
	auto *layout = new QHBoxLayout(this);

	this->foreground_button_ = new QPushButton(this);
	this->background_button_ = new QPushButton(this);
	this->swap_button_ = new QPushButton("⇄", this);

	this->foreground_button_->setToolTip("Set foreground colour");
	this->background_button_->setToolTip("Set background colour");
	this->swap_button_->setToolTip("Swap foreground and background colours");
	
	this->pan_mode_label_ = new QLabel("Panning mode:", this);
	this->pan_mode_box_ = new QComboBox(this);
	this->pan_mode_box_->addItem("Scroll");
	this->pan_mode_box_->addItem("Map-like");
	
	this->foreground_button_->setFixedSize(32, 32);
	this->background_button_->setFixedSize(32, 32);
	this->swap_button_->setFixedSize(32, 32);

	this->undo_button_ = new QPushButton("↶", this);
	this->redo_button_ = new QPushButton("↷", this);

	this->undo_button_->setFixedSize(32, 32);
	this->redo_button_->setFixedSize(32, 32);

	QObject::connect(this->undo_button_,
	                 &QPushButton::clicked,
	                 this,
	                 [this](bool _x)
	                 {
	                 	emit this->undo_command();
	                 });

	QObject::connect(this->redo_button_,
	                 &QPushButton::clicked,
	                 this,
	                 [this](bool _x)
	                 {
	                 	emit this->redo_command();
	                 });

	this->foreground_button_->setToolTip("Set foreground colour");
	this->background_button_->setToolTip("Set background colour");
	this->swap_button_->setToolTip("Swap foreground and background colours");

	QObject::connect(this->foreground_button_,
		         &QPushButton::clicked,
		         this,
		         &controls_panel_t::select_foreground_colour);

	QObject::connect(this->background_button_,
		         &QPushButton::clicked,
		         this,
		         &controls_panel_t::select_background_colour);

	QObject::connect(this->swap_button_,
		         &QPushButton::clicked,
		         this,
		         &controls_panel_t::swap_colours);

	this->update_colour_buttons();

	layout->addWidget(this->undo_button_);
	layout->addWidget(this->redo_button_);

	auto *line1 = new QFrame(this);
	line1->setFrameShape(QFrame::VLine);
	line1->setFrameShadow(QFrame::Sunken);
	layout->addWidget(line1);

	layout->addWidget(this->foreground_button_);
	layout->addWidget(this->swap_button_);
	layout->addWidget(this->background_button_);

	auto *line2 = new QFrame(this);
	line2->setFrameShape(QFrame::VLine);
	line2->setFrameShadow(QFrame::Sunken);
	layout->addWidget(line2);

	layout->addWidget(this->pan_mode_label_);
	layout->addWidget(this->pan_mode_box_);
	
	layout->addStretch(1);
}

QComboBox *
controls_panel_t::get_pan_mode_box() const
{
	return this->pan_mode_box_;
}

QColor
controls_panel_t::get_foreground_colour() const
{
	return this->foreground_colour_;
}

QColor
controls_panel_t::get_background_colour() const
{
	return this->background_colour_;
}

void
controls_panel_t::select_foreground_colour()
{
	QColor colour = QColorDialog::getColor(this->foreground_colour_, this, "Select Foreground Colour");

	if (colour.isValid())
	{
		this->foreground_colour_ = colour;
		this->update_colour_buttons();
		emit this->foreground_colour_changed(colour);
	}
}

void
controls_panel_t::select_background_colour()
{
	QColor colour = QColorDialog::getColor(this->background_colour_, this, "Select Background Colour");

	if (colour.isValid())
	{
		this->background_colour_ = colour;
		this->update_colour_buttons();
		emit this->background_colour_changed(colour);
	}
}

void
controls_panel_t::swap_colours()
{
	std::swap(this->foreground_colour_, this->background_colour_);
	this->update_colour_buttons();
	emit this->foreground_colour_changed(this->foreground_colour_);
	emit this->background_colour_changed(this->background_colour_);
}

void
controls_panel_t::update_colour_buttons()
{
	auto create_icon = [](const QColor &colour) -> QIcon
	{
		QPixmap pixmap(32, 32);
		pixmap.fill(colour);
		return (pixmap);
	};

	this->foreground_button_->setIcon(create_icon(this->foreground_colour_));
	this->background_button_->setIcon(create_icon(this->background_colour_));
}

} // namespace sprite_maker

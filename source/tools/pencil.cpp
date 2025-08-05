#include "tools/pencil.hpp"
#include "commands/draw_pixel.hpp"
#include <QDebug>

namespace sprite_maker
{

pencil_tool_t::pencil_tool_t()
:
	tool_t()
{
	this->options = new QWidget(nullptr);

	auto options_layout = new QVBoxLayout(this->options);

	auto shape_layout = new QHBoxLayout(this->options);

	auto shape_label = new QLabel("Shape", this->options);
	this->shape_combo_ = new QComboBox(this->options);
	this->shape_combo_->addItem("Square");
	this->shape_combo_->addItem("Circle");

	shape_layout->addWidget(shape_label, 0);
	shape_layout->addWidget(this->shape_combo_, 1);

	options_layout->addLayout(shape_layout, 0);

	auto radius_layout = new QHBoxLayout(this->options);

	auto radius_label = new QLabel("Radius: 1", this->options);
	this->radius_slider_ = new QSlider(Qt::Horizontal, this->options);
	this->radius_slider_->setRange(1, 256);
	this->radius_slider_->setValue(1);

	connect(this->radius_slider_, &QSlider::valueChanged,
	        this->options, [radius_label](int value)
	        { radius_label->setText(QString("Radius: %1").arg(value)); });

	radius_layout->addWidget(radius_label, 0);
	radius_layout->addWidget(this->radius_slider_, 1);

	options_layout->addLayout(radius_layout, 0);

	auto opacity_layout = new QHBoxLayout(this->options);

	auto opacity_label = new QLabel("Opacity: 100%", this->options);
	this->opacity_slider_ = new QSlider(Qt::Horizontal, this->options);
	this->opacity_slider_->setRange(0, 100);
	this->opacity_slider_->setValue(100);

	connect(this->opacity_slider_, &QSlider::valueChanged,
	        this->options, [opacity_label](int value)
	        { opacity_label->setText(QString("Opacity: %1%").arg(value)); });

	opacity_layout->addWidget(opacity_label, 0);
	opacity_layout->addWidget(this->opacity_slider_, 1);

	options_layout->addLayout(opacity_layout, 0);

	this->connect_checkbox_ = new QCheckBox("Connect Points", this->options);
	this->connect_checkbox_->setChecked(true);
	options_layout->addWidget(this->connect_checkbox_, 0);

	auto spacer = new QSpacerItem(0, 0, QSizePolicy::Minimum, QSizePolicy::Expanding);
	options_layout->addItem(spacer);

	this->options->setLayout(options_layout);
}

void
pencil_tool_t::action_began(const tool_action_kind_t kind, const QPoint image_pos)
{
	if (this->layers_.size() > 1) return;

	if (!this->layers_.at(0)) return;

	active_command_ = std::make_shared<draw_pixel_command_t>(this->layers_.at(0));

	this->active_kind_ = kind;

	// this->action_update(image_pos, true);
}

void
pencil_tool_t::action_update(const QPoint image_pos, const bool should_reset)
{
	if (this->layers_.size() != 1) return;

	if (!this->layers_.at(0) or !this->active_command_) return;

	auto layer = this->layers_.at(0);

	auto x = static_cast<std::size_t>(image_pos.x());
	auto y = static_cast<std::size_t>(image_pos.y());

	std::size_t last_x = x;
	std::size_t last_y = y;

	if (this->connect_checkbox_->isChecked() and this->last_point_.has_value() and not should_reset)
	{
		last_x = static_cast<std::size_t>(this->last_point_.value().x());
		last_y = static_cast<std::size_t>(this->last_point_.value().y());
	}

	QColor colour;

	switch (this->active_kind_)
	{
		case (tool_action_kind_t::LeftClick):
		{
			colour = this->foreground_colour_;
			break;
		}
		case (tool_action_kind_t::RightClick):
		{
			colour = this->background_colour_;
			break;
		}
	}

	auto red = static_cast<std::uint8_t>(colour.red());
	auto green = static_cast<std::uint8_t>(colour.green());
	auto blue = static_cast<std::uint8_t>(colour.blue());
	auto alpha = static_cast<std::uint8_t>(
	                           static_cast<float>(this->opacity_slider_->value())
	                           / 100.0f * 255.0f);

	std::uint32_t assembled_colour = (alpha << 24) | (blue << 16) | (green << 8) | red;

	auto draw_command = static_cast<draw_pixel_command_t *>(active_command_.get());

	int dx = static_cast<int>(x) - static_cast<int>(last_x);
	int dy = static_cast<int>(y) - static_cast<int>(last_y);

	int abs_dx = std::abs(dx);
	int abs_dy = std::abs(dy);

	int sx = dx >= 0 ? 1 : -1;
	int sy = dy >= 0 ? 1 : -1;

	int err = (abs_dx > abs_dy ? abs_dx : -abs_dy) / 2;
	int e2 = 0;

	std::size_t current_x = last_x;
	std::size_t current_y = last_y;

	int radius = this->radius_slider_->value();
	QString shape = this->shape_combo_->currentText();

	while (true)
	{
		if (radius <= 1)
		{
			auto offset = current_y * layer->width() + current_x;

			draw_command->add_pixel(offset, assembled_colour);
		}
		else
		{
			int r = radius;

			for (int oy = -r + 1; oy < r; ++oy)
			{
				for (int ox = -r + 1; ox < r; ++ox)
				{
					int px = static_cast<int>(current_x) + ox;
					int py = static_cast<int>(current_y) + oy;

					if (px < 0 or py < 0
					    or px > layer->width() - 1 or py > layer->height() - 1) continue;

					auto should_draw = false;

					if (shape == "Circle")
					{
						if ((ox * ox + oy * oy) < (r * r)) should_draw = true;
					}
					else should_draw = true;


					if (should_draw)
					{
						auto offset = py * layer->width() + px;

						draw_command->add_pixel(offset, assembled_colour);
					}
				}
			}
		}

		if (current_x == x and current_y == y) break;

		e2 = err;

		if (e2 > -abs_dx)
		{
			err -= abs_dy;
			current_x = static_cast<std::size_t>(static_cast<int>(current_x) + sx);
		}

		if (e2 < abs_dy)
		{
			err += abs_dx;
			current_y = static_cast<std::size_t>(static_cast<int>(current_y) + sy);
		}
	}

	draw_command->redo();

	this->last_point_ = image_pos;
}

std::shared_ptr<command_t>
pencil_tool_t::action_ended()
{
	last_point_ = std::nullopt;

	return std::move(active_command_);
}

void
pencil_tool_t::on_foreground_colour_changed(const QColor &colour)
{
	this->foreground_colour_ = colour;
}

void
pencil_tool_t::on_background_colour_changed(const QColor &colour)
{
	this->background_colour_ = colour;
}

void
pencil_tool_t::on_outline_data_request(const QPoint position)
{
	if (this->layers_.size() != 1) return;

	if (!this->layers_.at(0) or !this->active_command_) return;

	int radius = this->radius_slider_->value();
	QString shape = this->shape_combo_->currentText();

	const int diameter = radius * 2;

	QImage mask(diameter + 2, diameter + 2, QImage::Format_RGBA8888);
	mask.fill(0);

	for (int y = 0; y < diameter; ++y)
	{
		for (int x = 0; x < diameter; ++x)
		{
			const int dx = x - radius;
			const int dy = y - radius;

			bool inside = false;

			if (shape == "Circle") inside = dx * dx + dy * dy < radius * radius;
			else if (shape == "Square") inside = true;

			if (inside) mask.setPixelColor(x + 1, y + 1, QColor(0, 0, 0, 0xFF));
		}
	}

	emit this->new_outline_data(mask);
}

QWidget *
pencil_tool_t::get_options()
{
	return this->options;
}

} // namespace sprite_maker

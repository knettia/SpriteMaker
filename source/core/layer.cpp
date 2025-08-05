#include "layer.hpp"

namespace sprite_maker
{

layer_t::layer_t(const std::size_t width,
                 const std::size_t height,
                 const std::string_view name)
:
	visible_(true),
	active_(true),
	pixels_(width * height, 0x00000000), // Transparent black
	name_(name),
	width_(width),
	height_(height)
{
}

std::size_t
layer_t::width() const
{
	return this->width_;
}

std::size_t
layer_t::height() const
{
	return this->height_;
}

bool
layer_t::visible() const
{
	return this->visible_;
}

bool
layer_t::active() const
{
	return this->active_;
}

void
layer_t::set_visible(bool x)
{
	this->visible_ = x;
}

void
layer_t::set_active(bool x)
{
	this->active_ = x;
}

[[nodiscard]] const std::uint32_t *
layer_t::pixels() const
{
	return this->pixels_.data();
}

[[nodiscard]] std::vector<std::uint32_t>
layer_t::composited_pixels(std::size_t width, std::size_t height) const
{
	auto composited_pixels = std::vector<std::uint32_t>(width * height);

	for (std::uint32_t i = 0; i < width * height; ++i)
	{
		composited_pixels[i] = 0x00000000; // Transparent black
	}

	for (std::size_t i = 0; i < width * height; ++i)
	{
		std::uint32_t src_pixel = this->pixels_[i];

		// Assume pixel format is 0xAARRGGBB
		std::uint8_t alpha = (src_pixel >> 24) & 0xFF;

		if (alpha == 0) continue;
		else if (alpha == 255) composited_pixels[i] = src_pixel;
		else
		{
			std::uint32_t dst_pixel = composited_pixels[i];

			std::uint8_t dst_r = (dst_pixel >> 16) & 0xFF;
			std::uint8_t dst_g = (dst_pixel >> 8) & 0xFF;
			std::uint8_t dst_b = dst_pixel & 0xFF;
			std::uint8_t dst_a = (dst_pixel >> 24) & 0xFF;

			std::uint8_t src_r = (src_pixel >> 16) & 0xFF;
			std::uint8_t src_g = (src_pixel >> 8) & 0xFF;
			std::uint8_t src_b = src_pixel & 0xFF;

			std::uint8_t inv_alpha = 255 - alpha;

			std::uint8_t out_r = (src_r * alpha + dst_r * inv_alpha) / 255;
			std::uint8_t out_g = (src_g * alpha + dst_g * inv_alpha) / 255;
			std::uint8_t out_b = (src_b * alpha + dst_b * inv_alpha) / 255;
			std::uint8_t out_a = std::min(dst_a + alpha, 255);

			composited_pixels[i] = (out_a << 24) | (out_r << 16) | (out_g << 8) | out_b;
		}
	}

	return composited_pixels;
}

[[nodiscard]] std::string_view
layer_t::name() const
{
	return this->name_;
}

void
layer_t::set_name(std::string_view x)
{
	this->name_ = std::string(x);
}


} // namespace sprite_maker

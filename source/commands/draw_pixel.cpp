#include "commands/draw_pixel.hpp"

#include <utility>

namespace sprite_maker
{

draw_pixel_command_t::draw_pixel_command_t(std::shared_ptr<layer_t> layer)
:
	layer_(std::move(layer))
{
}

void
draw_pixel_command_t::add_pixel(std::size_t offset,
                                std::uint32_t new_colour)
{
	if (!this->layer_) return;

	// std::uint32_t offset = y * canvas_width_ + x;
	std::uint32_t old_colour = this->layer_->pixels_[offset];

	if (old_colour == new_colour) return; 

	pixel_change_t change {};
	change.offset = offset;
	change.old_colour = old_colour;
	change.new_colour = new_colour;

	this->pixels_.emplace_back(std::move(change));

	this->layer_->pixels_[offset] = new_colour;
}

void
draw_pixel_command_t::undo()
{
	if (this->layer_ == nullptr)
	{
		return;
	}

	for (const pixel_change_t &change : this->pixels_)
	{
		this->layer_->pixels_[change.offset] = change.old_colour;
	}
}

void
draw_pixel_command_t::redo()
{
	if (this->layer_ == nullptr)
	{
		return;
	}

	for (const pixel_change_t &change : this->pixels_)
	{
		this->layer_->pixels_[change.offset] = change.new_colour;
	}
}

} // namespace sprite_maker

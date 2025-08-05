#pragma once

#include <vector>
#include "core/command.hpp"
#include "core/layer.hpp"

namespace sprite_maker
{

class draw_pixel_command_t : public command_t
{
public:
	draw_pixel_command_t(std::shared_ptr<layer_t> layer);

	void
	add_pixel(std::size_t offset,
	          std::uint32_t new_colour);

	void
	undo() override;

	void
	redo() override;
private:
	struct pixel_change_t
	{
		std::uint32_t offset;
		std::uint32_t old_colour {};
		std::uint32_t new_colour {};
	};

	std::shared_ptr<layer_t> layer_ {};
	std::uint32_t canvas_width_ { 256 };

	std::vector<pixel_change_t> pixels_ {};
};

} // namespace sprite_maker

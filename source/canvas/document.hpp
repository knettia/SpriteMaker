#pragma once

#include <vector>
#include <memory>
#include <string>
#include <cstdint>

#include "core/layer.hpp"

namespace sprite_maker
{

class canvas_document_t
{
public:
	explicit canvas_document_t(std::size_t width, std::size_t height);

	[[nodiscard]]
	std::size_t
	width() const;

	[[nodiscard]]
	std::size_t
	height() const;

	[[nodiscard]]
	std::vector<std::shared_ptr<layer_t>> const &
	layers() const;

	[[nodiscard]]
	std::vector<std::shared_ptr<layer_t>>
	selected_layers();

	void
	add_layer(std::shared_ptr<layer_t> layer);

	void
	remove_layer(std::size_t index);

	void
	rename_layer(std::size_t index, std::string_view new_name);

	void
	move_layer(std::size_t from, std::size_t to);

	void
	select_layers(std::vector<std::size_t> index);

	void
	clear_layers();

	[[nodiscard]]
	std::vector<std::uint32_t>
	composite_pixels(bool show_invisible, bool show_inactive) const;

	[[nodiscard]]
	bool
	save_to_file(std::string const &path) const;

	bool
	load_from_file(std::string const &path);

private:
	std::size_t width_;
	std::size_t height_;

	std::vector<std::shared_ptr<layer_t>> layers_;
	std::vector<std::shared_ptr<layer_t>> selected_layers_;
};

} // namespace sprite_maker

#include "document.hpp"

#include <fstream>
#include <algorithm>

namespace sprite_maker
{

canvas_document_t::canvas_document_t(std::size_t width, std::size_t height)
:
	width_(width),
	height_(height)
{
	auto master = std::make_shared<layer_t>(width, height, "Master");

	this->layers_.push_back(master);

	this->selected_layers_.push_back(master);
}

std::size_t
canvas_document_t::width() const
{
	return this->width_;
}

std::size_t
canvas_document_t::height() const
{
	return this->height_;
}

std::vector<std::shared_ptr<layer_t>> const &
canvas_document_t::layers() const
{
	return this->layers_;
}

std::vector<std::shared_ptr<layer_t>>
canvas_document_t::selected_layers()
{
	return this->selected_layers_;
}

void
canvas_document_t::add_layer(std::shared_ptr<layer_t> layer)
{
	this->layers_.push_back(layer);
	
	this->selected_layers_.clear();
	this->selected_layers_.push_back(layer);
}

void
canvas_document_t::remove_layer(std::size_t index)
{
	if (index < this->layers_.size()) this->layers_.erase(this->layers_.begin() + index);

	this->selected_layers_.clear();
	this->selected_layers_.push_back(this->layers_.front());
}

void
canvas_document_t::rename_layer(std::size_t index, std::string_view name)
{
	if (index < this->layers_.size()) this->layers_.at(index)->set_name(name);
}

void
canvas_document_t::move_layer(std::size_t from, std::size_t to)
{
	if (from >= this->layers_.size() or to >= this->layers_.size() or from == to) return;

	auto layer = this->layers_.at(from);
	this->layers_.erase(this->layers_.begin() + from);
	this->layers_.insert(this->layers_.begin() + to, layer);
}

void
canvas_document_t::select_layers(std::vector<std::size_t> indices)
{
	auto layers = std::vector<std::shared_ptr<layer_t>>();

	for (auto index : indices) layers.push_back(this->layers_.at(index));

	this->selected_layers_ = layers;
}

void
canvas_document_t::clear_layers()
{
	this->layers_.clear();
}

std::vector<std::uint32_t>
canvas_document_t::composite_pixels(bool show_invisible, bool show_inactive) const
{
	std::vector<std::uint32_t> result(this->width_ * this->height_, 0x00000000);

	for (auto layer : this->layers_)
	{
		if ((!show_invisible and !layer->visible()) or (!show_inactive and !layer->active())) continue;

		auto pixels = layer->pixels();

		for (std::size_t i = 0; i < this->width_ * this->height_; ++i)
		{
			std::uint32_t src = pixels[i];
			std::uint8_t alpha = (src >> 24) & 0xFF;

			if (alpha == 0) continue;
			else if (alpha == 255) result[i] = src;
			else
			{
				std::uint32_t dst = result[i];

				std::uint8_t dst_r = (dst >> 16) & 0xFF;
				std::uint8_t dst_g = (dst >> 8) & 0xFF;
				std::uint8_t dst_b = dst & 0xFF;
				std::uint8_t dst_a = (dst >> 24) & 0xFF;

				std::uint8_t src_r = (src >> 16) & 0xFF;
				std::uint8_t src_g = (src >> 8) & 0xFF;
				std::uint8_t src_b = src & 0xFF;

				std::uint8_t inv_a = 255 - alpha;

				std::uint8_t out_r = (src_r * alpha + dst_r * inv_a) / 255;
				std::uint8_t out_g = (src_g * alpha + dst_g * inv_a) / 255;
				std::uint8_t out_b = (src_b * alpha + dst_b * inv_a) / 255;
				std::uint8_t out_a = std::min(dst_a + alpha, 255);

				result[i] = (out_a << 24) | (out_r << 16) | (out_g << 8) | out_b;
			}
		}
	}

	return result;
}

// bool
// canvas_document_t::save_to_file(std::string const &path) const
// {
// 	std::ofstream out(path, std::ios::binary);
// 	if (!out)
// 	{
// 		return false;
// 	}

// 	auto w = static_cast<std::uint32_t>(this->width_);
// 	auto h = static_cast<std::uint32_t>(this->height_);
// 	auto count = static_cast<std::uint32_t>(this->layers_.size());

// 	out.write(reinterpret_cast<char *>(&w), sizeof(w));
// 	out.write(reinterpret_cast<char *>(&h), sizeof(h));
// 	out.write(reinterpret_cast<char *>(&count), sizeof(count));

// 	for (auto const &layer : this->layers_)
// 	{
// 		std::string_view name = layer->name();
// 		auto name_len = static_cast<std::uint32_t>(name.length());
// 		std::uint8_t visible = layer->visible() ? 1 : 0;
// 		std::uint8_t active = layer->active() ? 1 : 0;

// 		out.write(reinterpret_cast<char *>(&name_len), sizeof(name_len));
// 		out.write(name.data(), name_len);
// 		out.write(reinterpret_cast<char *>(&visible), sizeof(visible));
// 		out.write(reinterpret_cast<char *>(&active), sizeof(active));
// 		out.write(reinterpret_cast<const char *>(layer->pixels_.data()),
// 		          static_cast<std::streamsize>(layer->pixels_.size() * sizeof(std::uint32_t)));
// 	}

// 	return true;
// }

// bool
// canvas_document_t::load_from_file(std::string const &path)
// {
// 	std::ifstream in(path, std::ios::binary);
// 	if (!in)
// 	{
// 		return false;
// 	}

// 	std::uint32_t w = 0, h = 0, count = 0;

// 	in.read(reinterpret_cast<char *>(&w), sizeof(w));
// 	in.read(reinterpret_cast<char *>(&h), sizeof(h));
// 	in.read(reinterpret_cast<char *>(&count), sizeof(count));

// 	if (w == 0 || h == 0 || count == 0)
// 	{
// 		return false;
// 	}

// 	this->width_ = w;
// 	this->height_ = h;
// 	this->layers_.clear();

// 	for (std::uint32_t i = 0; i < count; ++i)
// 	{
// 		std::uint32_t name_len = 0;
// 		in.read(reinterpret_cast<char *>(&name_len), sizeof(name_len));

// 		std::string name(name_len, '\0');
// 		in.read(&name[0], name_len);

// 		std::uint8_t visible = 0;
// 		std::uint8_t active = 0;
// 		in.read(reinterpret_cast<char *>(&visible), sizeof(visible));
// 		in.read(reinterpret_cast<char *>(&active), sizeof(active));

// 		auto layer = std::make_shared<layer_t>(w, h, name);
// 		layer->set_visible(visible != 0);
// 		layer->set_active(active != 0);

// 		in.read(reinterpret_cast<char *>(layer->pixels_.data()),
// 		        static_cast<std::streamsize>(w * h * sizeof(std::uint32_t)));

// 		this->layers_.push_back(layer);
// 	}

// 	return true;
// }

} // namespace sprite_maker

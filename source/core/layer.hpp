#pragma once

#include <string>
#include <vector>
#include <cstdint>

namespace sprite_maker
{

class layer_t
{
private:
	bool visible_;
	bool active_;

	std::size_t width_;
	std::size_t height_;

	std::string name_;
public:
	std::vector<std::uint32_t> pixels_;
	
	layer_t(const std::size_t width,
	        const std::size_t height,
	        const std::string_view name = "Layer");

	layer_t(const layer_t &other) = default;
	layer_t(layer_t &&other) noexcept = default;
	layer_t &operator=(const layer_t &other) = default;
	layer_t &operator=(layer_t &&other) noexcept = default;
	~layer_t() = default;

	[[nodiscard]]
	std::size_t
	width() const;

	[[nodiscard]]
	std::size_t
	height() const;

	[[nodiscard]]
	bool
	visible() const;

	[[nodiscard]]
	bool
	active() const;

	void
	set_visible(bool x);

	void
	set_active(bool x);

	[[nodiscard]]
	const std::uint32_t *
	pixels() const;

	[[nodiscard]]
	std::vector<std::uint32_t>
	composited_pixels(std::size_t width, std::size_t height) const;

	[[nodiscard]]
	std::string_view
	name() const;

	void
	set_name(std::string_view x);
};

}

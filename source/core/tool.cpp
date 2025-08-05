#include "core/tool.hpp"

namespace sprite_maker
{

tool_t::tool_t()
:
	QWidget(nullptr)
{
}

void
tool_t::set_layers(std::vector<std::shared_ptr<layer_t>> layers)
{
	this->layers_ = layers;
}

} // namespace sprite_maker

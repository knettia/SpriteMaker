#include <core/command.hpp>

namespace sprite_maker
{

void
command_stack_t::append(std::shared_ptr<command_t> command)
{
	if (command == nullptr)
	{
		return;
	}

	if (index_ < commands_.size())
	{
		commands_[index_] = std::move(command);
		commands_.resize(index_ + 1);
	}
	else
	{
		commands_.emplace_back(std::move(command));
	}

	this->commit();
}

void
command_stack_t::commit()
{
	if (index_ >= commands_.size() || commands_[index_] == nullptr)
	{
		return;
	}

	++index_;
	commands_.resize(index_);
}

void
command_stack_t::undo()
{
	if (index_ == 0)
	{
		return;
	}

	--index_;
	commands_[index_]->undo();
}

void
command_stack_t::redo()
{
	if (index_ >= commands_.size())
	{
		return;
	}

	commands_[index_]->redo();
	++index_;
}

[[nodiscard]] bool
command_stack_t::can_undo() const
{
	return index_ > 0;
}

[[nodiscard]] bool
command_stack_t::can_redo() const
{
	return index_ < commands_.size();
}

void
command_stack_t::clear()
{
	commands_.clear();
	index_ = 0;
}

} // sprite_maker

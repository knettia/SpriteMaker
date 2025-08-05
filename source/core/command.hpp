#pragma once

#include <vector>
#include <memory>
#include <cstddef>

namespace sprite_maker
{

class command_t
{
public:
	virtual ~command_t() = default;
	
	virtual void
	undo() = 0;

	virtual void
	redo() = 0;
};

class command_stack_t
{
public:
	void
	append(std::shared_ptr<command_t> command);

	void
	commit();

	void
	undo();

	void
	redo();

	[[nodiscard]] bool
	can_undo() const;

	[[nodiscard]] bool
	can_redo() const;

	void
	clear();
private:
	std::vector<std::shared_ptr<command_t>> commands_ {};
	std::size_t index_ {};
};

} // sprite_maker

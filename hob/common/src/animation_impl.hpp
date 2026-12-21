#pragma once

#include "animation.hpp"

namespace hob
{

class animation_impl final
{
public:
	animation_impl(std::vector<std::string>&& frames) noexcept;

	const std::string& play() noexcept;

	void stop() noexcept;

	bool operator==(const animation_impl& other) const noexcept;

private:
	const std::vector<std::string> frames;

	std::ptrdiff_t frame_index;
};

} // namespace hob

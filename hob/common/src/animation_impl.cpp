#include "animation_impl.hpp"

namespace hob
{

animation_impl::animation_impl(std::vector<std::string>&& frames) noexcept
    : frames{ std::move(frames) }
    , frame_index{ -1 }
{
}

const std::string& animation_impl::play() noexcept
{
	frame_index = (frame_index + 1) % frames.size();
	return frames[frame_index];
}

void animation_impl::stop() noexcept
{
	frame_index = -1;
}

bool animation_impl::operator==(const animation_impl& other) const noexcept
{
	return frames == other.frames;
}

} // namespace hob

#include "animation.hpp"

namespace hob
{

animation::animation(std::vector<std::string>&& frames)
    : frames{ std::move(frames) }
    , frame_index{ -1 }
{
}

const std::string& animation::play()
{
	frame_index = (frame_index + 1) % frames.size();
	return frames[frame_index];
}

void animation::stop()
{
	frame_index = -1;
}

} // namespace hob

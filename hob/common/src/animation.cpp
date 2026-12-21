#include "animation.hpp"

#include <cassert>

#include "animation_impl.hpp"

namespace hob
{

animation::animation(std::vector<std::string>&& frames)
    : pimpl{ std::make_shared<animation_impl>(std::move(frames)) }
{
}

animation::~animation() noexcept = default;

const std::string& animation::play() noexcept
{
	assert(nullptr != pimpl);
	return pimpl->play();
}

void animation::stop() noexcept
{
	assert(nullptr != pimpl);
	pimpl->stop();
}

bool animation::operator==(const animation& other) const noexcept
{
	assert(nullptr != pimpl);
	return *pimpl == *other.pimpl;
}

} // namespace hob

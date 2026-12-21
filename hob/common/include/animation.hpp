#pragma once

#include <memory>
#include <string>
#include <vector>

#include "export.hpp"

namespace hob
{

class animation_impl;

class HOB_API animation final
{
public:
	animation(std::vector<std::string>&& frames);

	~animation() noexcept;

	const std::string& play() noexcept;

	void stop() noexcept;

	bool operator==(const animation& other) const noexcept;

private:
	const std::shared_ptr<animation_impl> pimpl;
};

} // namespace hob

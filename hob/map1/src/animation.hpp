#pragma once

#include <string>
#include <vector>

namespace hob
{

class animation final
{
public:
	animation(std::vector<std::string>&& frames);

	const std::string& play();

	void stop();

private:
	const std::vector<std::string> frames;

	std::ptrdiff_t frame_index;
};

} // namespace hob

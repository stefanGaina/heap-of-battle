#include "config.hpp"

#include <fstream>

namespace hob
{

config::config(const std::string_view config_file)
    : parser(nlohmann::json::parse(std::ifstream{ config_file.data() }))
{
}

std::uint32_t config::get_width() const
{
	return parser["width"];
}

std::uint32_t config::get_height() const
{
	return parser["height"];
}

std::string config::get_title() const
{
	return parser["title"];
}

std::string config::get_icon() const
{
	return parser["icon"];
}

std::string config::get_scenes_directory() const
{
	return parser["scenes_directory"];
}

std::string config::get_starting_scene() const
{
	return parser["starting_scene"];
}

} // namespace hob

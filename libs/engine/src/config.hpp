#pragma once

#include <nlohmann/json.hpp>

namespace hob
{

class config final
{
public:
	config(std::string_view config_file);

	std::uint32_t get_width() const;

	std::uint32_t get_height() const;

	std::string get_title() const;

	std::string get_icon() const;

	float get_joystick_threshold() const;

	std::string get_scenes_directory() const;

	std::string get_starting_scene() const;

private:
	const nlohmann::json parser;
};

} // namespace hob

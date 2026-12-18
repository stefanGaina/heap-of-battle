#include "config.hpp"

#include <fstream>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/spdlog.h>

namespace hob
{

config::config(const std::string_view config_file)
    : parser(nlohmann::json::parse(std::ifstream{ config_file.data() }))
{
	nlohmann::json  console_config = parser["console_sink"];
	nlohmann::json  file_config    = parser["file_sink"];
	std::shared_ptr console_sink   = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
	std::shared_ptr file_sink      = std::make_shared<spdlog::sinks::basic_file_sink_mt>(file_config["file"], true);
	std::shared_ptr logger         = std::make_shared<spdlog::logger>("logger", spdlog::sinks_init_list{ console_sink, file_sink });

	console_sink->set_level(console_config["level"]);
	console_sink->set_pattern(console_config["pattern"]);

	file_sink->set_level(file_config["level"]);
	file_sink->set_pattern(file_config["pattern"]);

	logger->set_level(spdlog::level::trace);
	spdlog::set_default_logger(logger);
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

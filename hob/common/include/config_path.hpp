#pragma once

#include <string>

constexpr std::string config_path(const std::string& config_file)
{
	static constexpr std::string CONFIG_DIR = "config";
	return CONFIG_DIR + '/' + config_file + ".json";
}

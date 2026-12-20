#pragma once

#include <spdlog/spdlog.h>
#include <string>

#include "export.hpp"

namespace hob::engine
{

class HOB_API application_if
{
public:
	virtual void set_scene(const std::string& scene_name) = 0;

	virtual void stop() = 0;
};

} // namespace hob::engine

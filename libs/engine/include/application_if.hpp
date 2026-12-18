#pragma once

#include <string>
#include <spdlog/spdlog.h>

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

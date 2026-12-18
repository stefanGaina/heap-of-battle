#pragma once

#include <filesystem>
#include <memory>

#include "application_if.hpp"

namespace hob::engine
{

class application_impl;

class HOB_API application final : public application_if
{
public:
	application(std::string_view config_file);

	~application() noexcept;

	void run();

	void set_scene(const std::string& scene_name) override;

	void stop() override;

private:
	const std::unique_ptr<application_impl> pimpl;
};

} // namespace hob::engine

#pragma once

#include <SFML/Window/VideoMode.hpp>
#include <filesystem>
#include <memory>

#include "application_if.hpp"

namespace hob::engine
{

class application_impl;

class HOB_API application final : public application_if
{
public:
	application(const sf::VideoMode&         mode,
	            const std::string&           title,
	            const std::filesystem::path& scenes_directory);

	~application() noexcept;

	void run(const std::string& scene_name);

	void run();

	void set_icon(const std::filesystem::path& icon_file);

	void set_scene(const std::string& scene_name) override;

	void stop() override;

private:
	const std::unique_ptr<application_impl> pimpl;
};

} // namespace hob::engine

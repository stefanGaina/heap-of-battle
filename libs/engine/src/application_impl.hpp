#pragma once

#include <SFML/Graphics/RenderWindow.hpp>
#include <dylib.hpp>

#include "application_if.hpp"
#include "asset_manager.hpp"

namespace hob::engine
{

class scene;

class application_impl final : public application_if
{
public:
	application_impl(const sf::VideoMode&         mode,
	                 const std::string&           title,
	                 const std::filesystem::path& scenes_directory);

	~application_impl() noexcept;

	void run(const std::string& scene_name);

	void run();

	void set_icon(const std::filesystem::path& icon_file);

	void set_scene(const std::string& scene_name) override;

	void stop() override;

private:
	void run_game_loop();

	void handle_events();

	void update_scene(sf::Clock& timer);

	void draw();

private:
	sf::RenderWindow window;

	asset_manager assets;

	std::filesystem::path scenes_directory;

	std::unique_ptr<dylib::library> scene_lib;

	std::unique_ptr<dylib::library> prev_scene_lib;

	std::unique_ptr<scene> curr_scene;

	std::unique_ptr<scene> prev_scene;

	bool is_running;
};

} // namespace hob::engine

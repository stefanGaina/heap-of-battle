#include "application_impl.hpp"

#include <SFML/Graphics/Image.hpp>

#include "config.hpp"
#include "scene.hpp"

namespace hob::engine
{

application_impl::application_impl(const std::string_view config_file)
    : window{}
    , assets{}
    , scenes_directory{}
    , scene_lib{}
    , curr_scene{ nullptr }
    , is_running{ false }
{
	const config config = config_file;

	SPDLOG_DEBUG("Using SFML version: {}.{}.{}.", SFML_VERSION_MAJOR, SFML_VERSION_MINOR, SFML_VERSION_PATCH);
	// SPDLOG_DEBUG("Using dylib version: {}.{}.{}.", DYLIB_VERSION_MAJOR, DYLIB_VERSION_MINOR, DYLIB_VERSION_PATCH);
	SPDLOG_DEBUG("Using nlohmann_json version: {}.{}.{}.", NLOHMANN_JSON_VERSION_MAJOR, NLOHMANN_JSON_VERSION_MINOR, NLOHMANN_JSON_VERSION_PATCH);
	SPDLOG_DEBUG("Window is being created.");

	// TODO: make it fullscreen.
	window.create(sf::VideoMode{ { config.get_width(), config.get_height() } }, config.get_title(), sf::Style::Titlebar | sf::Style::Close);
	if (!window.isOpen())
	{
		throw std::runtime_error{ "Failed to create window!" };
	}
	window.setIcon(sf::Image{ config.get_icon() });
	window.setJoystickThreshold(config.get_joystick_threshold());

	SPDLOG_INFO("Window has been created successfully!");

	scenes_directory = config.get_scenes_directory();
	set_scene(config.get_starting_scene());
}

application_impl::~application_impl() noexcept = default;

void application_impl::run()
{
	assert(nullptr != curr_scene);
	assert(!is_running);

	SPDLOG_INFO("Game loop is being started!");

	sf::Clock timer = {};

	is_running = true;
	while (is_running)
	{
		handle_events();
		update_scene(timer);
		draw();
	}
}

void application_impl::set_scene(const std::string& scene_name)
{
	SPDLOG_INFO("Scene is being set: \"{}/{}\"", scenes_directory.string(), scene_name);

	using create_scene_fn = scene* (*)(application_if&, asset_manager&);

	std::unique_ptr       dynamic_lib  = std::make_unique<dylib::library>(scenes_directory / scene_name, dylib::decorations::os_default());
	const create_scene_fn create_scene = reinterpret_cast<create_scene_fn>(dynamic_lib->get_symbol("create_scene"));
	scene* const          scene_handle = create_scene(*this, assets);
	std::unique_ptr       next_scene   = nullptr != scene_handle ? std::unique_ptr<scene>{ scene_handle }
	                                                             : throw std::runtime_error{ std::format("Failed to create \"{}\" scene!", scene_name) };

	prev_scene = std::move(curr_scene);
	curr_scene = std::move(next_scene);

	prev_scene_lib = std::move(scene_lib);
	scene_lib      = std::move(dynamic_lib);
}

void application_impl::stop()
{
	SPDLOG_INFO("Game loop is being stopped!");
	is_running = false;
}

void application_impl::handle_events()
{
	assert(window.isOpen());
	assert(nullptr != curr_scene);

	while (const std::optional event = window.pollEvent())
	{
		curr_scene->handle_event(*event);
	}
}

void application_impl::update_scene(sf::Clock& timer)
{
	curr_scene->update(timer.restart().asSeconds());
	prev_scene     = nullptr;
	prev_scene_lib = nullptr;
}

void application_impl::draw()
{
	assert(window.isOpen());
	assert(nullptr != curr_scene);

	window.clear();

	for (const drawable_ref& drawable : curr_scene->get_drawables())
	{
		window.draw(drawable.get());
	}

	window.display();
}

} // namespace hob::engine

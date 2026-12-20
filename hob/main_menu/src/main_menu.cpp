#include "main_menu.hpp"

#include "application_if.hpp"
#include "asset_manager.hpp"
#include "config_path.hpp"
#include "export.hpp"

namespace hob
{

main_menu::main_menu(engine::application_if& app,
                     engine::asset_manager&  assets)
    : scene{ app,
	         assets }
    , song{ assets.open_music("assets/music/theme.flac") }
    , sprites{ json_parser{ config_path("main_menu"),
	                        assets }
	               .get_sprites() }
{
	song.setVolume(10.0f);
	song.play();
}

engine::drawable_list main_menu::get_drawables()
{
	engine::drawable_list drawables = {};

	for (const auto& [_, sprite] : sprites)
	{
		drawables.push_front(*sprite);
	}

	return drawables;
}

void main_menu::on_event(const sf::Event::KeyPressed& event)
{
	try
	{
		app.set_scene("hob_map1");
	}
	catch (const std::exception& exception)
	{
		SPDLOG_CRITICAL("Exception caught: {}", exception.what());
	}
}

extern "C" HOB_API engine::scene* create_scene(engine::application_if& app,
                                               engine::asset_manager&  assets)
{
	SPDLOG_DEBUG("Main menu is being created.");

	try
	{
		return new main_menu{ app, assets };
	}
	catch (const std::exception& exception)
	{
		SPDLOG_CRITICAL("Exception caught: {}", exception.what());
		return nullptr;
	}
}

} // namespace hob

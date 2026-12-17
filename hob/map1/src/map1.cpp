#include "map1.hpp"

#include <print>

#include "application_if.hpp"
#include "config_path.hpp"
#include "json_parser.hpp"
#include "player.hpp"

namespace hob
{

map1::map1(engine::application_if& app,
           engine::asset_manager&  assets)
    : scene{ app,
	         assets }
{
	initialize();
}

engine::drawable_list map1::get_drawables()
{
	engine::drawable_list drawables = {};

	for (const std::unique_ptr<engine::scene>& child : children)
	{
		drawables.splice_after(drawables.before_begin(), child->get_drawables());
	}

	return drawables;
}

void map1::initialize()
{
	const json_parser parser = { config_path("map1"), assets };
	children.push_back(std::make_unique<player>(app, assets, parser.get_children()[0]));
}

extern "C" HOB_API engine::scene* create_scene(engine::application_if& app,
                                               engine::asset_manager&  assets)
{
	try
	{
		return new map1{ app, assets };
	}
	catch (const std::exception& exception)
	{
		std::println("{}", exception.what());
		return nullptr;
	}
}

} // namespace hob

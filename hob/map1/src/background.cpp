#include "background.hpp"

namespace hob
{

background::background(engine::application_if& app,
                       engine::asset_manager&  assets,
                       const std::string_view  config_file)
    : scene{ app,
	         assets }
    , sprites{ json_parser{ config_file,
	                        assets }
	               .get_sprites() }
{
}

engine::drawable_list background::get_drawables()
{
	engine::drawable_list drawables = {};

	for (const auto& [_, sprite] : sprites)
	{
		drawables.push_front(*sprite);
	}

	return drawables;
}

} // namespace hob

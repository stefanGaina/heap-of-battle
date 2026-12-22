#pragma once

#include "json_parser.hpp"
#include "scene.hpp"

namespace hob
{

class background final : public engine::scene
{
public:
	background(engine::application_if& app,
	           engine::asset_manager&  assets,
	           std::string_view        config_file);

	engine::drawable_list get_drawables() override;

private:
	sprite_map sprites;
};

} // namespace hob

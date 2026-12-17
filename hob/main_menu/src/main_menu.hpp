#pragma once

#include <SFML/Audio/Music.hpp>
#include <SFML/Graphics/Sprite.hpp>

#include "json_parser.hpp"
#include "scene.hpp"

namespace hob
{

class HOB_API main_menu final : public engine::scene
{
public:
	main_menu(engine::application_if& app,
	          engine::asset_manager&  assets);

	engine::drawable_list get_drawables() override;

private:
	void on_event(const sf::Event::KeyPressed& event) override;

private:
	sf::Music& song;

	sprite_map sprites;
};

} // namespace hob

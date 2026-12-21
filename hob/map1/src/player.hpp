#pragma once

#include "animation.hpp"
#include "json_parser.hpp"
#include "scene.hpp"

namespace hob
{

class player final : public engine::scene
{
public:
	player(engine::application_if& app,
	       engine::asset_manager&  assets,
	       std::string_view        config_file);

	engine::drawable_list get_drawables() override;

private:
	void on_event(const sf::Event::JoystickMoved& event) override;

	void on_update(float delta_time) override;

	void update_animation();

	void change_sprite(const std::string& new_sprite);

private:
	using animation_ref = std::optional<std::reference_wrapper<animation>>;

	sprite_map sprites;

	animation_map animations;

	animation_ref curr_animation;

	std::shared_ptr<sf::Sprite> curr_sprite;

	sf::Vector2f position;

	float elapsed_time;
};

} // namespace hob

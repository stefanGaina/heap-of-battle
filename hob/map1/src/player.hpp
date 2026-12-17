#pragma once

#include "json_parser.hpp"
#include "scene.hpp"
// #include "animation.hpp"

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
	void on_event(const sf::Event::MouseButtonPressed& event) override;

	void on_event(const sf::Event::MouseButtonReleased& event) override;

	void on_update(float delta_time) override;

	void initialize(std::string_view       config_file,
	                engine::asset_manager& assets);

private:
	//	using animation_map = std::unordered_map<std::string_view, animation>;

	//	using animation_ref = std::optional<std::reference_wrapper<animation>>;

	sprite_map sprites;

	//	animation_map animations;

	//	animation_ref animation_curr;

	std::shared_ptr<sf::Sprite> curr_sprite;

	float elapsed_time;

	std::size_t curr_frame;

	bool is_moving;
};

} // namespace hob

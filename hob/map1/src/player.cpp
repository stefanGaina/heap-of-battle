#include "player.hpp"

namespace hob
{

player::player(engine::application_if& app,
               engine::asset_manager&  assets,
               const std::string_view  config_file)
    : scene{ app,
	         assets }
    , sprites{}
    , curr_sprite{ nullptr }
    , elapsed_time{ 0.0f }
    , curr_frame{ 0UL }
    , is_moving{ false }
{
	initialize(config_file, assets);
}

engine::drawable_list player::get_drawables()
{
	return { *curr_sprite };
}

void player::on_event(const sf::Event::MouseButtonPressed& event)
{
	if (sf::Mouse::Button::Right != event.button)
	{
		return;
	}

	is_moving    = true;
	elapsed_time = 0.0f;
}

void player::on_event(const sf::Event::MouseButtonReleased& event)
{
	if (sf::Mouse::Button::Right != event.button)
	{
		return;
	}

	is_moving   = false;
	curr_sprite = sprites["up_idle"];
}

void player::on_update(const float delta_time)
{
	static const std::vector<std::string> ANIMATION_TEST = { "up_walk_0", "up_walk_1", "up_walk_2", "up_walk_3" };

	elapsed_time += delta_time;

	if (elapsed_time >= 0.1f)
	{
		elapsed_time = 0.0f;

		if (!is_moving)
		{
			curr_sprite = sprites["up_idle"];
			return;
		}

		curr_frame  = (curr_frame + 1) % ANIMATION_TEST.size();
		curr_sprite = sprites[ANIMATION_TEST[curr_frame]];
	}
}

void player::initialize(const std::string_view config_file,
                        engine::asset_manager& assets)
{
	const json_parser parser = { config_file, assets };

	sprites     = parser.get_sprites();
	curr_sprite = sprites["up_idle"];
}

} // namespace hob

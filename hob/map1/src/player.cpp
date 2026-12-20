#include "player.hpp"

namespace hob
{

player::player(engine::application_if& app,
               engine::asset_manager&  assets,
               const std::string_view  config_file)
    : scene{ app,
	         assets }
    , sprites{}
    , animations{ { "up_walk",
	                std::vector<std::string>{ "up_walk_0",
	                                          "up_walk_1",
	                                          "up_walk_2",
	                                          "up_walk_3" } },
	              { "up_right_walk",
	                std::vector<std::string>{ "up_right_walk_0",
	                                          "up_right_walk_1",
	                                          "up_right_walk_2",
	                                          "up_right_walk_3" } },
	              { "right_walk",
	                std::vector<std::string>{ "right_walk_0",
	                                          "right_walk_1",
	                                          "right_walk_2",
	                                          "right_walk_3" } },
	              { "down_right_walk",
	                std::vector<std::string>{ "down_right_walk_0",
	                                          "down_right_walk_1",
	                                          "down_right_walk_2",
	                                          "down_right_walk_3" } },
	              { "down_walk",
	                std::vector<std::string>{ "down_walk_0",
	                                          "down_walk_1",
	                                          "down_walk_2",
	                                          "down_walk_3" } } }
    , curr_animation{ animations.at("up_walk") }
    , curr_sprite{ nullptr }
    , position{ 0.0f,
	            0.0f }
    , elapsed_time{ 0.0f }
{
	const json_parser parser = { config_file, assets };

	sprites     = parser.get_sprites();
	curr_sprite = sprites.at("up_idle");
	curr_sprite->setPosition({ 500, 500 });
}

engine::drawable_list player::get_drawables()
{
	return { *curr_sprite };
}

void player::on_event(const sf::Event::JoystickMoved& event)
{
	static constexpr float DEADZONE = 30.0f;

	if (sf::Joystick::Axis::X == event.axis)
	{
		position.x = std::abs(event.position) < DEADZONE ? 0.0f : 0.0f < event.position ? 1.0f : -1.0f;
	}
	else if (sf::Joystick::Axis::Y == event.axis)
	{
		position.y = std::abs(event.position) < DEADZONE ? 0.0f : 0.0f < event.position ? 1.0f : -1.0f;
	}
}

void player::on_update(const float delta_time)
{
	static constexpr float PLAYER_SPEED = 200.0f;

	const float movement  = PLAYER_SPEED * delta_time;
	bool        is_moving = false;

	if (0.0f != position.y)
	{
		curr_sprite->move({ 0.0f, movement * position.y });
		is_moving = true;
	}

	if (0.0f != position.x)
	{
		curr_sprite->move({ movement * position.x, 0.0f });
		is_moving = true;
	}

	elapsed_time += delta_time;

	while (elapsed_time >= 0.1f)
	{
		elapsed_time -= 0.1f;

		const sf::Vector2f position = curr_sprite->getPosition();

		if (!is_moving)
		{
			curr_sprite = sprites.at("up_idle");
		}
		else
		{
			// TODO: handle all directions.
			if (0.0f < position.y)
			{
				curr_animation = animations.at("right_walk");
			}
			else
			{
				curr_animation = animations.at("up_walk");
			}

			curr_sprite = sprites.at(curr_animation->get().play());
		}
		curr_sprite->setPosition(position);
	}
}

} // namespace hob

#include "player.hpp"

namespace hob
{

player::player(engine::application_if& app,
               engine::asset_manager&  assets,
               const std::string_view  config_file)
    : scene{ app,
	         assets }
    , sprites{}
    , animations{}
    , curr_animation{ std::nullopt }
    , curr_sprite{ nullptr }
    , position{ 0.0f,
	            0.0f }
    , elapsed_time{ 0.0f }
{
	const json_parser parser = { config_file, assets };

	sprites    = parser.get_sprites();
	animations = parser.get_animations();

	curr_sprite = sprites.at("right_idle");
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
	static constexpr float PLAYER_SPEED   = 200.0f;
	static constexpr float FRAME_DURATION = 0.1f;

	const float movement = PLAYER_SPEED * delta_time;

	if (0.0f != position.y)
	{
		curr_sprite->move({ 0.0f, movement * position.y });
	}

	if (0.0f != position.x)
	{
		curr_sprite->move({ movement * position.x, 0.0f });
	}

	update_animation();

	if (std::nullopt == curr_animation)
	{
		return;
	}

	elapsed_time += delta_time;

	while (elapsed_time >= FRAME_DURATION)
	{
		elapsed_time -= FRAME_DURATION;
		change_sprite(curr_animation->get().play());
	}
}

void player::update_animation()
{
	animation_ref new_animation = std::nullopt;

	if (0.0f < position.x && 0.0f == position.y)
	{
		new_animation = animations.at("right_walk");
	}
	else if (0.0f < position.x && 0.0f < position.y)
	{
		new_animation = animations.at("down_right_walk");
	}
	else if (0.0f < position.x && 0.0f > position.y)
	{
		new_animation = animations.at("up_right_walk");
	}
	else if (0.0f == position.x && 0.0f < position.y)
	{
		new_animation = animations.at("down_walk");
	}
	else if (0.0f == position.x && 0.0f > position.y)
	{
		new_animation = animations.at("up_walk");
	}
	else if (0.0f > position.x && 0.0f == position.y)
	{
		new_animation = animations.at("left_walk");
	}
	else if (0.0f > position.x && 0.0f < position.y)
	{
		new_animation = animations.at("down_left_walk");
	}
	else if (0.0f > position.x && 0.0f > position.y)
	{
		new_animation = animations.at("up_left_walk");
	}

	if (std::nullopt == new_animation)
	{
		if (std::nullopt == curr_animation)
		{
			return;
		}

		if (animations.at("right_walk") == curr_animation)
		{
			change_sprite("right_idle");
		}
		else if (animations.at("down_right_walk") == curr_animation)
		{
			change_sprite("down_right_idle");
		}
		else if (animations.at("up_right_walk") == curr_animation)
		{
			change_sprite("up_right_idle");
		}
		else if (animations.at("down_walk") == curr_animation)
		{
			change_sprite("down_idle");
		}
		else if (animations.at("up_walk") == curr_animation)
		{
			change_sprite("up_idle");
		}
		else if (animations.at("left_walk") == curr_animation)
		{
			change_sprite("left_idle");
		}
		else if (animations.at("down_left_walk") == curr_animation)
		{
			change_sprite("down_left_idle");
		}
		else if (animations.at("up_left_walk") == curr_animation)
		{
			change_sprite("up_left_idle");
		}

		curr_animation = std::nullopt;
		return;
	}

	if (std::nullopt != curr_animation)
	{
		if (new_animation->get() == curr_animation->get())
		{
			return;
		}

		curr_animation->get().stop();
	}

	curr_animation = new_animation;
	change_sprite(curr_animation->get().play());
	elapsed_time = 0.0f;
}

void player::change_sprite(const std::string& new_sprite)
{
	const sf::Vector2f curr_position = curr_sprite->getPosition();

	curr_sprite = sprites.at(new_sprite);
	curr_sprite->setPosition(curr_position);
}

} // namespace hob

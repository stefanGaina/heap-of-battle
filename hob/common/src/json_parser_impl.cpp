#include "json_parser_impl.hpp"

#include <fstream>

namespace hob
{

json_parser_impl::json_parser_impl(const std::string_view file_path,
                                   engine::asset_manager& assets)
    : parser(nlohmann::json::parse(std::ifstream{ file_path.data() }))
    , assets{ assets }
{
}

std::vector<std::string> json_parser_impl::get_children() const
{
	std::vector<std::string> children = {};

	for (const nlohmann::json& child : parser.at("children"))
	{
		children.push_back(child);
	}

	return children;
}

sprite_map json_parser_impl::get_sprites() const
{
	sprite_map sprites = {};

	for (const nlohmann::json& sprite : parser.at("sprites"))
	{
		// Using std::make_shared leads to an inexplicable bug where Sprites are not drawn.
		// The same works inside hob_engine, just not inside a plugin (Windows specific).
		// This is why a raw pointer is first constructed and then moved to the shared pointer.
		sprites.emplace(sprite.at("name"), std::shared_ptr<sf::Sprite>{ get_sprite(sprite) });
	}

	return sprites;
}

text_map json_parser_impl::get_texts() const
{
	text_map texts = {};

	for (const nlohmann::json& text : parser.at("texts"))
	{
		// TODO
	}

	return texts;
}

animation_map json_parser_impl::get_animations() const
{
	animation_map animations = {};

	for (const nlohmann::json& animation : parser.at("animations"))
	{
		animations.emplace(animation.at("name"), get_animation(animation));
	}

	return animations;
}

sf::Sprite* json_parser_impl::get_sprite(const nlohmann::json& sprite) const
{
	const nlohmann::json& frame       = sprite.at("frame");
	const nlohmann::json& scale       = sprite.at("scale");
	const nlohmann::json& position    = sprite.at("position");
	const nlohmann::json& original    = sprite.at("original");
	const nlohmann::json& trim_offset = sprite.at("trim_offset");
	const sf::IntRect     dimension   = { { frame.at("x"), frame.at("y") }, { frame.at("w"), frame.at("h") } };
	const sf::Vector2f    origin      = { original.at("w").get<float>() / 2.0f - trim_offset.at("x").get<float>(),
	                                      original.at("h").get<float>() - trim_offset.at("y").get<float>() };

	return new sf::Sprite{
		assets.create_sprite(sprite.at("texture"), dimension, { scale.at("x"), scale.at("y") }, { position.at("x"), position.at("y") }, origin)
	};
}

animation json_parser_impl::get_animation(const nlohmann::json& animation) const
{
	std::vector<std::string> frames = {};

	for (const nlohmann::json& frame : animation.at("frames"))
	{
		frames.push_back(frame);
	}

	return frames;
}

} // namespace hob

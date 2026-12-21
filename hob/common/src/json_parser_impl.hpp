#pragma once

#include <nlohmann/json.hpp>

#include "json_parser.hpp"

namespace hob
{

class json_parser_impl final
{
public:
	json_parser_impl(std::string_view       file_path,
	                 engine::asset_manager& assets);

	std::vector<std::string> get_children() const;

	sprite_map get_sprites() const;

	text_map get_texts() const;

	animation_map get_animations() const;

private:
	sf::Sprite* get_sprite(const nlohmann::json& sprite) const;

	animation get_animation(const nlohmann::json& animation) const;

private:
	const nlohmann::json parser;

	engine::asset_manager& assets;
};

} // namespace hob

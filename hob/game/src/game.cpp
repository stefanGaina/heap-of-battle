#include "game.hpp"

#include "application.hpp"
#include "config.hpp"

namespace hob
{

void run_game(const std::string_view config_file)
{
	const config        config = config_file;
	engine::application app    = { sf::VideoMode{ { config.get_width(), config.get_height() } }, config.get_title(), config.get_scenes_directory() };

	app.set_icon(config.get_icon());
	app.run(config.get_starting_scene());
}

} // namespace hob

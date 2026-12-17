#include <cstdint>
#include <cstdlib>
#include <print>

#include "config_path.hpp"
#include "game.hpp"

std::int32_t main(const std::int32_t argc,
                  char** const       args)
{
	try
	{
		hob::run_game(1 < argc ? args[0] : config_path("config"));
	}
	catch (std::exception& exception)
	{
		std::println("{}", exception.what());
		return EXIT_FAILURE;
	}

	return EXIT_SUCCESS;
}

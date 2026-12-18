#include <cstdint>
#include <cstdlib>

#include "application.hpp"
#include "config_path.hpp"

std::int32_t main(const std::int32_t argc,
                  char** const       args)
{
	try
	{
		hob::engine::application app = { 1 < argc ? args[0] : config_path("config") };
		app.run();
	}
	catch (std::exception& exception)
	{
		spdlog::critical("Exception caught: {}", exception.what());
		return EXIT_FAILURE;
	}

	return EXIT_SUCCESS;
}

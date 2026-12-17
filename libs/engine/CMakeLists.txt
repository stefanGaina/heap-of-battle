add_library(hob_engine SHARED)

file(GLOB SOURCES "src/*.cpp")
target_sources(hob_engine PRIVATE ${SOURCES})

target_compile_definitions(hob_engine
	PRIVATE HOB_EXPORTS
)

target_include_directories(hob_engine
	PUBLIC
	include
)

target_link_libraries(hob_engine PUBLIC
	SFML::Window
	SFML::Graphics
	SFML::Audio
	nlohmann_json::nlohmann_json
	dylib
)

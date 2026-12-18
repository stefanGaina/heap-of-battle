include(FetchContent)

FetchContent_Declare(
	SFML
	GIT_REPOSITORY https://github.com/SFML/SFML.git
	GIT_TAG 3.1.0
	GIT_SHALLOW ON
)

FetchContent_Declare(
	nlohmann_json
	GIT_REPOSITORY https://github.com/nlohmann/json.git
	GIT_TAG v3.12.0
	GIT_SHALLOW ON
)

FetchContent_Declare(
	spdlog
	GIT_REPOSITORY https://github.com/gabime/spdlog.git
	GIT_TAG v1.17.0
	GIT_SHALLOW ON
)

FetchContent_Declare(
	dylib
	GIT_REPOSITORY https://github.com/martin-olivier/dylib.git
	GIT_TAG v3.0.1
	GIT_SHALLOW ON
)

FetchContent_MakeAvailable(
	SFML
	nlohmann_json
	spdlog
	dylib
)

add_subdirectory(engine)

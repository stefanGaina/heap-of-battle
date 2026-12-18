#include "application.hpp"

#include "application_impl.hpp"

namespace hob::engine
{

application::application(const std::string_view config_file)
    : pimpl{ std::make_unique<application_impl>(config_file) }
{
}

application::~application() noexcept = default;

void application::run()
{
	assert(nullptr != pimpl);
	pimpl->run();
}

void application::set_scene(const std::string& scene_name)
{
	assert(nullptr != pimpl);
	pimpl->set_scene(scene_name);
}

void application::stop()
{
	assert(nullptr != pimpl);
	pimpl->stop();
}

} // namespace hob::engine

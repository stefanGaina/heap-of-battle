#pragma once

#include <SFML/Graphics/Drawable.hpp>
#include <SFML/Window/Event.hpp>
#include <spdlog/spdlog.h>
#include <forward_list>
#include <memory>
#include <vector>

#include "export.hpp"

namespace hob::engine
{

class asset_manager;
class application_if;

using drawable_ref = std::reference_wrapper<sf::Drawable>;

using drawable_list = std::forward_list<drawable_ref>;

class HOB_API scene
{
public:
	scene(application_if& app,
	      asset_manager&  assets);

	virtual ~scene() noexcept;

	scene(const scene&) = delete;

	scene(scene&&) noexcept = delete;

	scene& operator=(const scene&) = delete;

	scene& operator=(scene&&) noexcept = delete;

	void handle_event(const sf::Event& event);

	void update(float delta_time);

	virtual drawable_list get_drawables() = 0;

protected:
	application_if& app;

	asset_manager& assets;

	std::vector<std::unique_ptr<scene>> children;

private:
	virtual void on_event(const sf::Event::Closed& event);

	virtual void on_event(const sf::Event::Resized& event);

	virtual void on_event(const sf::Event::FocusLost& event);

	virtual void on_event(const sf::Event::FocusGained& event);

	virtual void on_event(const sf::Event::TextEntered& event);

	virtual void on_event(const sf::Event::KeyPressed& event);

	virtual void on_event(const sf::Event::KeyReleased& event);

	virtual void on_event(const sf::Event::MouseWheelScrolled& event);

	virtual void on_event(const sf::Event::MouseButtonPressed& event);

	virtual void on_event(const sf::Event::MouseButtonReleased& event);

	virtual void on_event(const sf::Event::MouseMoved& event);

	virtual void on_event(const sf::Event::MouseMovedRaw& event);

	virtual void on_event(const sf::Event::MouseEntered& event);

	virtual void on_event(const sf::Event::MouseLeft& event);

	virtual void on_event(const sf::Event::JoystickButtonPressed& event);

	virtual void on_event(const sf::Event::JoystickButtonReleased& event);

	virtual void on_event(const sf::Event::JoystickMoved& event);

	virtual void on_event(const sf::Event::JoystickConnected& event);

	virtual void on_event(const sf::Event::JoystickDisconnected& event);

	virtual void on_event(const sf::Event::TouchBegan& event);

	virtual void on_event(const sf::Event::TouchMoved& event);

	virtual void on_event(const sf::Event::TouchEnded& event);

	virtual void on_event(const sf::Event::SensorChanged& event);

	virtual void on_update(float delta_time);
};

extern "C" HOB_API scene* create_scene(application_if& app,
                                       asset_manager&  assets);

} // namespace hob::engine

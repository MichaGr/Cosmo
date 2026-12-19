#include "InputSystem.h"
#include "../World.h"

namespace Cosmo {
namespace Systems {

InputSystem::InputSystem(sf::RenderWindow* window) : m_window(window)
{
    m_name = "InputSystem";
}

InputSystem::~InputSystem() = default;

void InputSystem::init(World* world)
{
    m_world = world;
}

void InputSystem::onUpdate()
{
    auto& camera = *m_world->getCamera();
    sf::Event event;
    while (m_window->pollEvent(event))
    {
        if (event.type == sf::Event::Closed ||
            (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape))
        {
            m_world->kill();
            return;
        }
        if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
        {
            m_dragging = true;
            m_previous = {event.mouseButton.x, event.mouseButton.y};
        }
        if (event.type == sf::Event::LostFocus ||
            (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left))
            m_dragging = false;

        if (event.type == sf::Event::MouseMoved && m_dragging)
        {
            const sf::Vector2i current(event.mouseMove.x, event.mouseMove.y);
            camera.horizontalAngle -= (current.x - m_previous.x) * 0.16f;
            camera.verticalAngle -= (current.y - m_previous.y) * 0.16f;
            m_previous = current;
        }
    }
    if (!m_window->hasFocus()) return;

    using Key = sf::Keyboard;
    const float step = m_deltaTime * (Key::isKeyPressed(Key::LShift) ? 48.0f : 14.0f);
    const auto right = glm::normalize(glm::cross(camera.direction, camera.up));
    if (Key::isKeyPressed(Key::W)) camera.position += camera.direction * step;
    if (Key::isKeyPressed(Key::S)) camera.position -= camera.direction * step;
    if (Key::isKeyPressed(Key::D)) camera.position += right * step;
    if (Key::isKeyPressed(Key::A)) camera.position -= right * step;
    if (Key::isKeyPressed(Key::E)) camera.position.y += step;
    if (Key::isKeyPressed(Key::Q)) camera.position.y -= step;
}

} // namespace Systems
} // namespace Cosmo

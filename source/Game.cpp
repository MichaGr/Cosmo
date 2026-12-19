#include "Game.h"

#include "Systems/InputSystem.h"
#include "Systems/ViewSystem.h"
#include "Systems/TerrainSpawnerSystem.h"

#include "Components/MeshComponent.h"

#include <iostream>
#include "CosmoConfig.h"
#include <stdexcept>
namespace Cosmo
{
	Game::Game()
	{
		m_world = std::make_unique<World>();
		m_running = true;
	}

	Game::~Game()
	{
		std::cout << "Avg FrameTime: " << (m_totalFrames > 0 ? m_totalFrameTime / m_totalFrames : 0.0f) << std::endl;
	}

	void Game::init()
	{
		//init window
		sf::ContextSettings settings;
        settings.majorVersion = OPENGL_MAJOR_VERSION;
        settings.minorVersion = OPENGL_MINOR_VERSION;
        settings.depthBits = DEPTH_BITS;
        settings.stencilBits = STENCIL_BITS;
        settings.antialiasingLevel = ANTIALIASING_LEVEL;
        settings.attributeFlags = sf::ContextSettings::Attribute::Core;
        m_window = std::make_unique<sf::RenderWindow>(sf::VideoMode(1440, 900),
            "Cosmo",
            sf::Style::Titlebar | sf::Style::Close,
			settings);
        if (!m_window->isOpen())
            throw std::runtime_error("Could not create the Cosmo window.");
        m_window->setFramerateLimit(FRAME_LIMIT);

		// activate the window
		m_window->setActive(true);

        m_world->initComponentPool<Components::Mesh>();
        m_world->addSystem<Systems::InputSystem>(0,0,m_window.get());
        m_world->addSystem<Systems::ViewSystem>(1, 1);
        m_world->addSystem<Systems::TerrainSpawnerSystem>(2, 2);

		this->initGLEW();
        glCullFace(GL_BACK);
        glEnable(GL_CULL_FACE);
		m_world->init(m_window.get());
	}

	void Game::initGLEW()
	{
		glewExperimental = GL_TRUE;
        if (glewInit() != GLEW_OK || !GLEW_VERSION_4_5)
            throw std::runtime_error("Cosmo requires OpenGL 4.5 or newer.");
	}

	void Game::run()
	{ 
        const float dt = 1.0f / PHYSICS_FRAMERATE;
		m_totalFrameTime = 0.0f;
		m_totalFrames = 0.0f;

		float accumulator = dt;
        clock.restart();

		while (m_world->isRunning())
		{
			float frameTime = clock.getElapsedTime().asSeconds();
			clock.restart();

			accumulator += frameTime;
			m_totalFrameTime += frameTime;
			m_totalFrames += 1.0f;

            while (accumulator >= dt)
            {
                m_world->update(dt);
                accumulator -= dt;
            }

			m_world->render();
		}
	}
}

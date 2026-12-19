#ifndef Cosmo_GAME_H
#define Cosmo_GAME_H

#include <memory>

#include "World.h"
#include "SFML/System/Clock.hpp"

namespace Cosmo
{

class Game
{
public: //methods
    Game();

    ~Game();

    void init();

    void run();


private: //methods
    void initGLEW();

private: //variables
    std::unique_ptr<sf::RenderWindow> m_window;
    std::unique_ptr<World>            m_world;
    bool                              m_running;
    sf::Clock                         clock;

    float m_totalFrameTime = 0.0f;
    float m_totalFrames = 0.0f;
};

} //namespace Cosmo

#endif //Cosmo_GAME_H

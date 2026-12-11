#ifndef GAME_HPP
#define GAME_HPP

#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include "ResourceManager.hpp"
#include "SharedTypes.hpp"

class GameState;

class Game {
public:
    Game();
    void run();

    void pushState(std::unique_ptr<GameState> state);
    void popState();
    void changeState(std::unique_ptr<GameState> state);
    void quit();

    sf::RenderWindow& getWindow();
    ResourceManager& getResources();

private:
    void processEvents();
    void update(float deltaTime);
    void render();

    sf::RenderWindow window_;
    std::vector<std::unique_ptr<GameState> > states_;
    std::unique_ptr<GameState> pendingState_;
    ResourceManager resources_;
    sf::Clock clock_;
    bool running_;
};

#endif

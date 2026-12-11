#include "../../include/core/Game.hpp"
#include "../../include/core/PlayState.hpp"
#include <memory>

Game::Game()
    : window_(sf::VideoMode(1200, 760), "Simulasi Billiard"),
      running_(true) {
    window_.setFramerateLimit(60);

    resources_.loadFont("main", "assets/fonts/arialbd.ttf");

    changeState(std::unique_ptr<GameState>(new MainMenuState(*this)));
}

void Game::run() {
    while (running_ && window_.isOpen()) {
        float dt = clock_.restart().asSeconds();
        processEvents();
        update(dt);
        render();
    }
}

void Game::processEvents() {
    sf::Event event;

    while (window_.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            quit();
            continue;
        }

        if (!states_.empty()) {
            states_.back()->handleEvent(event, window_);
        }

        if (pendingState_) {
            states_.clear();
            states_.push_back(std::move(pendingState_));
        }
    }
}

void Game::update(float dt) {
    if (!states_.empty()) states_.back()->update(dt);
}

void Game::render() {
    window_.clear(sf::Color(24, 27, 31));
    if (!states_.empty()) states_.back()->draw(window_);
    window_.display();
}

void Game::pushState(std::unique_ptr<GameState> state) {
    states_.push_back(std::move(state));
}

void Game::popState() {
    if (!states_.empty()) states_.pop_back();
    if (states_.empty()) quit();
}

void Game::changeState(std::unique_ptr<GameState> state) {
    if (states_.empty()) {
        states_.push_back(std::move(state));
    }
    else {
        pendingState_ = std::move(state);
    }
}

void Game::quit() {
    running_ = false;
    window_.close();
}

sf::RenderWindow& Game::getWindow() {
    return window_;
}

ResourceManager& Game::getResources() {
    return resources_;
}

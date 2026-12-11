#ifndef HUD_HPP
#define HUD_HPP

#include "Player.hpp"
#include "../entities/Ball.hpp"
#include <array>
#include <vector>

class HUD {
public:
    void setMessage(const std::string& message);
    void draw(sf::RenderTarget& target, const sf::Font* font,
              const std::array<Player, 2>& players, int currentPlayer,
              GameMode mode, TurnPhase phase, float power,
              const std::vector<Ball>& balls, bool paused,
              bool soundEnabled, bool aimLocked) const;

    static sf::FloatRect getPowerBarBounds();

private:
    std::string message_;
};

#endif

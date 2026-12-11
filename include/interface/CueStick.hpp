#ifndef CUE_STICK_HPP
#define CUE_STICK_HPP

#include <SFML/Graphics.hpp>
#include <vector>
#include "../entities/Ball.hpp"

class CueStick {
public:
    CueStick();

    void aimAt(const sf::Vector2f& mousePosition,
               const sf::Vector2f& cuePosition);

    void setPower(float power);
    void adjustPower(float amount);

    void draw(sf::RenderTarget& target,
              const sf::Vector2f& cuePosition,
              float cueRadius) const;

    void drawAimGuide(sf::RenderTarget& target,
                      const sf::Vector2f& cuePosition,
                      float cueRadius,
                      const sf::FloatRect& tableBounds,
                      const std::vector<Ball>& balls) const;

    const sf::Vector2f& getDirection() const;
    float getPower() const;

private:
    sf::Vector2f direction_;
    float power_;
};

#endif

#ifndef TABLE_HPP
#define TABLE_HPP

#include "../core/SharedTypes.hpp"

class Table {
public:
    Table(const sf::Vector2f& position = sf::Vector2f(100.f, 150.f),
          const sf::Vector2f& size = sf::Vector2f(900.f, 450.f));

    void draw(sf::RenderTarget& target) const;
    const sf::FloatRect& getBounds() const;
    const std::vector<Pocket>& getPockets() const;

    bool containsBallPosition(const sf::Vector2f& position, float ballRadius) const;
    bool isNearPocketOpening(const sf::Vector2f& position, float extra = 0.f) const;

private:
    sf::FloatRect bounds_;
    std::vector<Pocket> pockets_;
};

#endif

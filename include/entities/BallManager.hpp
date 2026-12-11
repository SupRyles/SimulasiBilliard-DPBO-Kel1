#ifndef BALL_MANAGER_HPP
#define BALL_MANAGER_HPP

#include "Ball.hpp"
#include "Table.hpp"
#include <vector>

class BallManager {
public:
    void setupRack(const Table& table, const sf::Vector2f& cuePosition);
    void reset(const Table& table, const sf::Vector2f& cuePosition);
    void draw(sf::RenderTarget& target, const sf::Font* font = NULL) const;

    Ball* getCueBall();
    const Ball* getCueBall() const;
    Ball* getBallByNumber(int number);
    const std::vector<Ball>& getBalls() const;
    std::vector<Ball>& getBalls();

    bool allStopped() const;
    int countRemaining(BallGroup group) const;
    bool isValidCuePosition(const sf::Vector2f& position, const Table& table) const;

private:
    std::vector<Ball> balls_;
};

#endif

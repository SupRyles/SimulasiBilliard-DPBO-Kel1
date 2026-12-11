#ifndef BALL_HPP
#define BALL_HPP

#include "../core/SharedTypes.hpp"

class Ball {
public:
    Ball(int number, BallType type, const sf::Vector2f& position,
         float radius = 11.f, float mass = 1.f);

    void update(float deltaTime);
    void applyImpulse(const sf::Vector2f& impulse);
    void pocket();
    void resetTo(const sf::Vector2f& position);
    void draw(sf::RenderTarget& target, const sf::Font* font = NULL) const;

    bool isMoving() const;
    float getSpeed() const;
    int getNumber() const;
    BallType getType() const;
    BallState getState() const;
    float getRadius() const;
    float getMass() const;
    const sf::Vector2f& getPosition() const;
    const sf::Vector2f& getVelocity() const;

    void setPosition(const sf::Vector2f& position);
    void setVelocity(const sf::Vector2f& velocity);

private:
    int number_;
    BallType type_;
    BallState state_;
    sf::Vector2f position_;
    sf::Vector2f velocity_;
    float radius_;
    float mass_;
};

#endif

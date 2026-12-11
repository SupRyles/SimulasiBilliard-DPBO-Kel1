#include "../../include/entities/Ball.hpp"
#include <cmath>
#include <algorithm>

Ball::Ball(int number, BallType type, const sf::Vector2f& position, float radius, float mass)
    : number_(number), type_(type), state_(BallState::Active), position_(position),
      velocity_(0.f, 0.f), radius_(radius), mass_(mass) {}

void Ball::update(float deltaTime) {
    if (state_ == BallState::Pocketed) return;
    const float dt = std::min(deltaTime, 0.05f);
    position_ += velocity_ * dt;
    velocity_ *= std::pow(0.991f, dt * 60.f);
    if (getSpeed() < 8.f) velocity_ = sf::Vector2f(0.f, 0.f);
}
void Ball::applyImpulse(const sf::Vector2f& impulse) {
    velocity_ += sf::Vector2f(impulse.x / mass_, impulse.y / mass_);
}
void Ball::pocket() { state_ = BallState::Pocketed; velocity_ = sf::Vector2f(0.f, 0.f); }
void Ball::resetTo(const sf::Vector2f& position) {
    position_ = position; velocity_ = sf::Vector2f(0.f, 0.f); state_ = BallState::Active;
}
void Ball::draw(sf::RenderTarget& target, const sf::Font* font) const {
    if (state_ == BallState::Pocketed) return;
    sf::CircleShape shadow(radius_); shadow.setOrigin(radius_, radius_);
    shadow.setPosition(position_.x + 2.f, position_.y + 3.f);
    shadow.setFillColor(sf::Color(0, 0, 0, 90)); target.draw(shadow);

    sf::CircleShape ball(radius_); ball.setOrigin(radius_, radius_); ball.setPosition(position_);
    sf::Color color = sf::Color::Yellow;
    if (type_ == BallType::Cue) color = sf::Color(245, 245, 238);
    else if (type_ == BallType::Eight) color = sf::Color(20, 20, 24);
    else if (type_ == BallType::Solid) {
        const sf::Color colors[7] = {sf::Color(245,194,25), sf::Color(35,80,190),
            sf::Color(210,35,40), sf::Color(110,45,145), sf::Color(235,120,20),
            sf::Color(25,130,65), sf::Color(125,35,35)};
        color = colors[(number_ - 1) % 7];
    } else if (type_ == BallType::Stripe) {
        const sf::Color colors[7] = {sf::Color(245,194,25), sf::Color(35,80,190),
            sf::Color(210,35,40), sf::Color(110,45,145), sf::Color(235,120,20),
            sf::Color(25,130,65), sf::Color(125,35,35)};
        color = colors[(number_ - 9) % 7];
    }
    ball.setFillColor(color); ball.setOutlineThickness(1.f);
    ball.setOutlineColor(sf::Color(15,15,15)); target.draw(ball);

    if (type_ == BallType::Stripe) {
        sf::RectangleShape stripe(sf::Vector2f(radius_ * 1.8f, radius_ * 0.78f));
        stripe.setOrigin(radius_ * 0.9f, radius_ * 0.39f); stripe.setPosition(position_);
        stripe.setFillColor(sf::Color(245,245,238)); target.draw(stripe);
    }
    if (number_ > 0 && font) {
        sf::CircleShape spot(5.3f); spot.setOrigin(5.3f,5.3f); spot.setPosition(position_);
        spot.setFillColor(sf::Color(250,250,245)); target.draw(spot);
        sf::Text text; text.setFont(*font); text.setString(std::to_string(number_));
        text.setCharacterSize(8); text.setFillColor(sf::Color::Black);
        sf::FloatRect bounds = text.getLocalBounds();
        text.setOrigin(bounds.left + bounds.width/2.f, bounds.top + bounds.height/2.f);
        text.setPosition(position_.x, position_.y - 0.5f); target.draw(text);
    }
    sf::CircleShape shine(2.4f);
    shine.setPosition(position_.x - radius_ * 0.48f, position_.y - radius_ * 0.55f);
    shine.setFillColor(sf::Color(255,255,255,150)); target.draw(shine);
}
bool Ball::isMoving() const { return getSpeed() > 0.1f; }
float Ball::getSpeed() const { return std::sqrt(velocity_.x*velocity_.x + velocity_.y*velocity_.y); }
int Ball::getNumber() const { return number_; }
BallType Ball::getType() const { return type_; }
BallState Ball::getState() const { return state_; }
float Ball::getRadius() const { return radius_; }
float Ball::getMass() const { return mass_; }
const sf::Vector2f& Ball::getPosition() const { return position_; }
const sf::Vector2f& Ball::getVelocity() const { return velocity_; }
void Ball::setPosition(const sf::Vector2f& position) { position_ = position; }
void Ball::setVelocity(const sf::Vector2f& velocity) { velocity_ = velocity; }

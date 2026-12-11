#include "../../include/entities/BallManager.hpp"

void BallManager::setupRack(const Table& table, const sf::Vector2f& cuePosition) {
    balls_.clear();
    balls_.push_back(Ball(0, BallType::Cue, cuePosition, 11.f));

    const sf::FloatRect& bounds = table.getBounds();
    const float startX = bounds.left + bounds.width * 0.70f;
    const float centerY = bounds.top + bounds.height / 2.f;
    const float spacing = 23.f;

    const int rackNumbers[5][5] = {
        {1, 0, 0, 0, 0},
        {9, 2, 0, 0, 0},
        {3, 8, 10, 0, 0},
        {4, 11, 5, 12, 0},
        {6, 13, 7, 14, 15}
    };

    for (int row = 0; row < 5; ++row) {
        for (int col = 0; col <= row; ++col) {
            int number = rackNumbers[row][col];
            BallType type = number == 8 ? BallType::Eight :
                (number <= 7 ? BallType::Solid : BallType::Stripe);
            sf::Vector2f position(
                startX + row * spacing * 0.88f,
                centerY + (col - row / 2.f) * spacing
            );
            balls_.push_back(Ball(number, type, position, 10.8f));
        }
    }
}

void BallManager::reset(const Table& table, const sf::Vector2f& cuePosition) {
    setupRack(table, cuePosition);
}
void BallManager::draw(sf::RenderTarget& target, const sf::Font* font) const {
    for (std::size_t i = 0; i < balls_.size(); ++i) balls_[i].draw(target, font);
}
Ball* BallManager::getCueBall() { return balls_.empty() ? NULL : &balls_[0]; }
const Ball* BallManager::getCueBall() const { return balls_.empty() ? NULL : &balls_[0]; }
Ball* BallManager::getBallByNumber(int number) {
    for (std::size_t i = 0; i < balls_.size(); ++i)
        if (balls_[i].getNumber() == number) return &balls_[i];
    return NULL;
}
const std::vector<Ball>& BallManager::getBalls() const { return balls_; }
std::vector<Ball>& BallManager::getBalls() { return balls_; }
bool BallManager::allStopped() const {
    for (std::size_t i = 0; i < balls_.size(); ++i)
        if (balls_[i].isMoving()) return false;
    return true;
}
int BallManager::countRemaining(BallGroup group) const {
    int count = 0;
    for (std::size_t i = 0; i < balls_.size(); ++i) {
        const Ball& ball = balls_[i];
        if (ball.getState() == BallState::Active &&
            ((group == BallGroup::Solid && ball.getType() == BallType::Solid) ||
             (group == BallGroup::Stripe && ball.getType() == BallType::Stripe))) ++count;
    }
    return count;
}
bool BallManager::isValidCuePosition(const sf::Vector2f& position, const Table& table) const {
    return table.containsBallPosition(position, 11.f);
}

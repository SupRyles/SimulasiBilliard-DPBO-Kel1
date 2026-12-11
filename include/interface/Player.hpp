#ifndef PLAYER_HPP
#define PLAYER_HPP

#include "../core/SharedTypes.hpp"

class Player {
public:
    explicit Player(const std::string& name = "Player");

    const std::string& getName() const;
    BallGroup getGroup() const;
    void assignGroup(BallGroup group);
    void addPocketedBall();
    int getPocketedCount() const;
    void reset();

private:
    std::string name_;
    BallGroup group_;
    int pocketedCount_;
};

#endif

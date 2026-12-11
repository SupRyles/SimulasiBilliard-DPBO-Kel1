#ifndef SHARED_TYPES_HPP
#define SHARED_TYPES_HPP

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

enum class GameMode { TwoPlayers, Practice };
enum class BallType { Cue, Solid, Stripe, Eight };
enum class BallState { Active, Pocketed };
enum class BallGroup { None, Solid, Stripe };
enum class TurnPhase { Aiming, Simulating, PlacingCueBall, GameOver };

struct Pocket {
    sf::Vector2f position;
    float radius;
};

struct ShotResult {
    int firstContactBall;
    bool cueBallPocketed;
    std::vector<int> pocketedBalls;

    ShotResult() : firstContactBall(-1), cueBallPocketed(false) {}
    void reset() { firstContactBall = -1; cueBallPocketed = false; pocketedBalls.clear(); }
    bool hasPocketed(int number) const {
        for (std::size_t i = 0; i < pocketedBalls.size(); ++i)
            if (pocketedBalls[i] == number) return true;
        return false;
    }
};

struct TurnOutcome {
    enum Type { KeepTurn, SwitchTurn, Foul, Win, Lose } type;
    std::string message;

    TurnOutcome(Type t = SwitchTurn, const std::string& m = "")
        : type(t), message(m) {}
};

class GameState {
public:
    virtual ~GameState() {}
    virtual void handleEvent(const sf::Event& event, sf::RenderWindow& window) = 0;
    virtual void update(float deltaTime) = 0;
    virtual void draw(sf::RenderTarget& target) = 0;
};

#endif

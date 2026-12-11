#ifndef PLAY_STATE_HPP
#define PLAY_STATE_HPP

#include "SharedTypes.hpp"
#include "../entities/Table.hpp"
#include "../entities/BallManager.hpp"
#include "../interface/CueStick.hpp"
#include "../interface/Player.hpp"
#include "../interface/HUD.hpp"
#include <array>
#include <SFML/Audio.hpp>

class Game;

// Menu utama sebelum pemain masuk ke permainan.
class MainMenuState : public GameState {
public:
    explicit MainMenuState(Game& game);

    void handleEvent(const sf::Event& event, sf::RenderWindow& window);
    void update(float deltaTime);
    void draw(sf::RenderTarget& target);

private:
    void startGame(GameMode mode);

    Game& game_;
    int selected_;
    bool showHelp_;
    sf::RectangleShape buttons_[5];
};

class PlayState : public GameState {
public:
    PlayState(Game& game, GameMode mode);
    void handleEvent(const sf::Event& event, sf::RenderWindow& window);
    void update(float deltaTime);
    void draw(sf::RenderTarget& target);

private:
    Game& game_;
    GameMode mode_;
    Table table_;
    BallManager balls_;
    CueStick cue_;
    std::array<Player, 2> players_;
    HUD hud_;
    ShotResult shotResult_;
    bool shotInProgress_;
    int currentPlayer_;
    TurnPhase phase_;
    bool paused_;
    bool soundEnabled_;
    bool shotHadRailContact_;
    sf::Vector2f cuePreviewPosition_;
    bool cuePreviewValid_;
    bool cuePlacementHintVisible_;
    bool adjustingPower_;
	bool aimLocked_;

	bool shotArmed_;
	sf::Vector2f powerAnchor_;
    bool showHelp_;
    std::string resultMessage_;
    std::string winnerName_;
	sf::RectangleShape endButtons_[2];
    sf::SoundBuffer shotSoundBuffer_;
    sf::Sound shotSound_;

    void takeShot();
    void resolveBallCollisions();
    void detectPockets();
    void finishShot();
    void switchTurn();
    bool canPlaceCueBall(const sf::Vector2f& position) const;
};

#endif

#include "../../include/interface/HUD.hpp"
#include <algorithm>

namespace {
sf::Color getPoolBallColor(int number) {
    const sf::Color colors[7] = {
        sf::Color(245, 194, 25), sf::Color(35, 80, 190),
        sf::Color(210, 35, 40), sf::Color(110, 45, 145),
        sf::Color(235, 120, 20), sf::Color(25, 130, 65),
        sf::Color(125, 35, 35)
    };
    const int index = number <= 7 ? number - 1 : number - 9;
    return colors[std::max(0, std::min(6, index))];
}

void drawBallIcon(sf::RenderTarget& target, const sf::Font* font,
                  int number, const sf::Vector2f& position) {
    const float radius = 9.f;
    sf::CircleShape shadow(radius);
    shadow.setOrigin(radius, radius);
    shadow.setPosition(position.x + 1.f, position.y + 1.5f);
    shadow.setFillColor(sf::Color(0, 0, 0, 95));
    target.draw(shadow);

    sf::CircleShape ball(radius);
    ball.setOrigin(radius, radius);
    ball.setPosition(position);
    ball.setFillColor(getPoolBallColor(number));
    ball.setOutlineThickness(0.8f);
    ball.setOutlineColor(sf::Color(235, 240, 230));
    target.draw(ball);

    if (number >= 9 && number <= 15) {
        sf::RectangleShape stripe(sf::Vector2f(16.f, 5.5f));
        stripe.setOrigin(8.f, 2.75f);
        stripe.setPosition(position);
        stripe.setFillColor(sf::Color(248, 248, 240));
        target.draw(stripe);
    }

    sf::CircleShape spot(4.8f);
    spot.setOrigin(4.8f, 4.8f);
    spot.setPosition(position);
    spot.setFillColor(sf::Color(250, 250, 245));
    target.draw(spot);

    if (font) {
        sf::Text numberText(std::to_string(number), *font, 7);
        numberText.setFillColor(sf::Color(20, 24, 22));
        const sf::FloatRect bounds = numberText.getLocalBounds();
        numberText.setOrigin(bounds.left + bounds.width / 2.f,
                             bounds.top + bounds.height / 2.f);
        numberText.setPosition(position.x, position.y - 0.7f);
        target.draw(numberText);
    }
}

void drawPlayerCard(sf::RenderTarget& target, const sf::Font& font,
                    const Player& player, int index, bool active,
                    GameMode mode, const std::vector<Ball>& balls) {
    const float x = 610.f + index * 285.f;
    const float y = 18.f;
    const float width = 275.f;
    const float height = 108.f;

    sf::RectangleShape card(sf::Vector2f(width, height));
    card.setPosition(x, y);
    card.setFillColor(active ? sf::Color(31, 62, 51) : sf::Color(31, 43, 40));
    card.setOutlineThickness(active ? 2.f : 1.f);
    card.setOutlineColor(active ? sf::Color(224, 177, 91) : sf::Color(83, 111, 98));
    target.draw(card);

    sf::RectangleShape accent(sf::Vector2f(4.f, height - 12.f));
    accent.setPosition(x + 7.f, y + 6.f);
    accent.setFillColor(active ? sf::Color(230, 181, 93) : sf::Color(93, 142, 113));
    target.draw(accent);

    sf::Text name(player.getName(), font, 16);
    name.setStyle(sf::Text::Bold);
    name.setFillColor(sf::Color(246, 246, 235));
    name.setPosition(x + 18.f, y + 9.f);
    target.draw(name);

    sf::Text pocketed("MASUK " + std::to_string(player.getPocketedCount()), font, 10);
    pocketed.setFillColor(sf::Color(191, 213, 198));
    const sf::FloatRect pocketedBounds = pocketed.getLocalBounds();
    pocketed.setPosition(x + width - pocketedBounds.width - 13.f, y + 13.f);
    target.draw(pocketed);

    BallGroup displayGroup = player.getGroup();
    bool unassigned = displayGroup == BallGroup::None;
    if (unassigned) {
        displayGroup = index == 0 ? BallGroup::Solid : BallGroup::Stripe;
    }

    std::string groupLabel;
    if (mode == GameMode::Practice) {
        groupLabel = displayGroup == BallGroup::Solid ? "SOLID BALLS" : "STRIPE BALLS";
    } else if (unassigned) {
        groupLabel = displayGroup == BallGroup::Solid
            ? "SOLID  /  BELUM DIKLAIM" : "STRIPE  /  BELUM DIKLAIM";
    } else {
        groupLabel = displayGroup == BallGroup::Solid ? "SOLID" : "STRIPE";
    }

    sf::Text groupText(groupLabel, font, 10);
    groupText.setStyle(sf::Text::Bold);
    groupText.setFillColor(displayGroup == BallGroup::Solid
        ? sf::Color(245, 202, 105) : sf::Color(135, 195, 240));
    groupText.setPosition(x + 18.f, y + 37.f);
    target.draw(groupText);

    int remaining = 0;
    std::vector<int> remainingNumbers;
    for (std::size_t i = 0; i < balls.size(); ++i) {
        const Ball& ball = balls[i];
        if (ball.getState() != BallState::Active) continue;
        if ((displayGroup == BallGroup::Solid && ball.getType() == BallType::Solid) ||
            (displayGroup == BallGroup::Stripe && ball.getType() == BallType::Stripe)) {
            ++remaining;
            remainingNumbers.push_back(ball.getNumber());
        }
    }

    sf::Text countText("TERSISA " + std::to_string(remaining), font, 10);
    countText.setFillColor(sf::Color(218, 230, 220));
    countText.setPosition(x + 18.f, y + 55.f);
    target.draw(countText);

    const float iconStartX = x + 18.f;
    for (std::size_t i = 0; i < remainingNumbers.size() && i < 7; ++i) {
        drawBallIcon(target, &font, remainingNumbers[i],
                     sf::Vector2f(iconStartX + 31.f * static_cast<float>(i), y + 88.f));
    }

    if (remaining == 0) {
        sf::Text clearText("SEMUA BOLA MASUK", font, 9);
        clearText.setFillColor(sf::Color(151, 220, 174));
        clearText.setPosition(x + 18.f, y + 81.f);
        target.draw(clearText);
    }
}
}

void HUD::setMessage(const std::string& message) {
    message_ = message;
}

sf::FloatRect HUD::getPowerBarBounds() {
    return sf::FloatRect(105.f, 111.f, 430.f, 17.f);
}

void HUD::draw(sf::RenderTarget& target, const sf::Font* font,
               const std::array<Player, 2>& players, int currentPlayer,
               GameMode mode, TurnPhase phase, float power,
               const std::vector<Ball>& balls, bool paused,
               bool soundEnabled, bool aimLocked) const {
    if (!font) return;

    sf::Text title("SIMULASI BILLIARD", *font, 25);
    title.setStyle(sf::Text::Bold);
    title.setFillColor(sf::Color(245, 238, 220));
    title.setPosition(105.f, 25.f);
    target.draw(title);

    const char* modeText = mode == GameMode::TwoPlayers
        ? "MODE 2 PEMAIN  /  8-BALL POOL" : "MODE LATIHAN  /  BEBAS BERMAIN";
    sf::Text modeLabel(modeText, *font, 11);
    modeLabel.setFillColor(sf::Color(174, 202, 184));
    modeLabel.setPosition(107.f, 61.f);
    target.draw(modeLabel);

    power = std::max(0.f, std::min(power, 100.f));
    sf::Text powerLabel("SHOT POWER", *font, 11);
    powerLabel.setStyle(sf::Text::Bold);
    powerLabel.setFillColor(sf::Color(235, 238, 225));
    powerLabel.setPosition(105.f, 88.f);
    target.draw(powerLabel);

    sf::Text powerValue(std::to_string(static_cast<int>(power + 0.5f)) + "%", *font, 12);
    powerValue.setStyle(sf::Text::Bold);
    powerValue.setFillColor(sf::Color(245, 205, 115));
    powerValue.setPosition(493.f, 87.f);
    target.draw(powerValue);

    sf::Text aimState(aimLocked ? "AIM LOCK" : "LIVE AIM", *font, 9);
    aimState.setStyle(sf::Text::Bold);
    aimState.setFillColor(aimLocked ? sf::Color(245, 205, 115)
                                    : sf::Color(145, 210, 175));
    aimState.setPosition(545.f, 91.f);
    target.draw(aimState);

    const sf::FloatRect barBounds = getPowerBarBounds();
    sf::RectangleShape barBackground(sf::Vector2f(barBounds.width, barBounds.height));
    barBackground.setPosition(barBounds.left, barBounds.top);
    barBackground.setFillColor(sf::Color(18, 29, 25));
    barBackground.setOutlineThickness(1.f);
    barBackground.setOutlineColor(sf::Color(101, 132, 112));
    target.draw(barBackground);

    const float innerWidth = (barBounds.width - 4.f) * power / 100.f;
    sf::RectangleShape barFill(sf::Vector2f(innerWidth, barBounds.height - 4.f));
    barFill.setPosition(barBounds.left + 2.f, barBounds.top + 2.f);
    barFill.setFillColor(power < 35.f ? sf::Color(82, 190, 125) :
        (power < 70.f ? sf::Color(226, 183, 83) : sf::Color(218, 105, 77)));
    target.draw(barFill);

    const float knobX = barBounds.left + 2.f + innerWidth;
    sf::CircleShape knob(7.f);
    knob.setOrigin(7.f, 7.f);
    knob.setPosition(knobX, barBounds.top + barBounds.height / 2.f);
    knob.setFillColor(sf::Color(248, 246, 230));
    knob.setOutlineThickness(2.f);
    knob.setOutlineColor(sf::Color(42, 62, 51));
    target.draw(knob);

	if (mode == GameMode::TwoPlayers) {

    for (int i = 0; i < 2; ++i) {
        drawPlayerCard(
            target,
            *font,
            players[i],
            i,
            i == currentPlayer,
            mode,
            balls
        );
    }

	} else {

    	drawPlayerCard(
        	target,
        	*font,
        	players[0],
        	0,
        	true,
        	mode,
        	balls
    	);

	}

    std::string status;
    if (paused) status = "DIJEDA - Tekan P untuk melanjutkan";
    else if (phase == TurnPhase::PlacingCueBall) status = "BALL IN HAND - Klik posisi bola putih yang valid";
    else if (phase == TurnPhase::GameOver) status = message_;
    else if (phase == TurnPhase::Simulating) status = "Bola sedang bergerak...";
    else status = mode == GameMode::TwoPlayers
        ? "Giliran: " + players[currentPlayer].getName()
        : "Mode latihan - atur tenaga dan coba berbagai arah pukulan";

    sf::Text messageText(message_, *font, 13);
    messageText.setFillColor(sf::Color(255, 211, 135));
    messageText.setPosition(105.f, 646.f);
    target.draw(messageText);

    sf::Text statusText(status, *font, 15);
    statusText.setFillColor(sf::Color(248, 244, 225));
    statusText.setPosition(105.f, 675.f);
    target.draw(statusText);

    sf::Text controls(
        "Gerak mouse di meja: bidik  |  Klik bar / Wheel / UP-DOWN: tenaga (bidikan terkunci)  |  Klik kanan / L: buka kunci  |  Klik kiri meja / SPACE: tembak",
        *font, 10);
    controls.setFillColor(sf::Color(190, 207, 194));
    controls.setPosition(105.f, 710.f);
    target.draw(controls);

    sf::Text shortcuts("P: Jeda   M: Suara " + std::string(soundEnabled ? "ON" : "OFF") +
                       "   H: Petunjuk   ESC: Menu", *font, 10);
    shortcuts.setFillColor(sf::Color(143, 164, 151));
    shortcuts.setPosition(105.f, 730.f);
    target.draw(shortcuts);
}

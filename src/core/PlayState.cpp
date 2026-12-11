#include "../../include/core/PlayState.hpp"
#include "../../include/core/Game.hpp"
#include "../../include/entities/Table.hpp"
#include "../../include/entities/BallManager.hpp"
#include "../../include/interface/CueStick.hpp"
#include "../../include/interface/HUD.hpp"
#include <cmath>
#include <algorithm>



MainMenuState::MainMenuState(Game& game)
    : game_(game), selected_(0), showHelp_(false) {
    const float buttonWidth = 310.f;
    const float buttonHeight = 52.f;
    const float startY = 300.f;

    for (int i = 0; i < 4; ++i) {
        buttons_[i].setSize(sf::Vector2f(buttonWidth, buttonHeight));
        buttons_[i].setOrigin(buttonWidth / 2.f, buttonHeight / 2.f);
        buttons_[i].setPosition(600.f, startY + i * 66.f);
        buttons_[i].setOutlineThickness(2.f);
        buttons_[i].setOutlineColor(sf::Color(220, 235, 220));
    }
}

void MainMenuState::startGame(GameMode mode) {
    game_.changeState(std::unique_ptr<GameState>(new PlayState(game_, mode)));
}

void MainMenuState::handleEvent(const sf::Event& event, sf::RenderWindow& window) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Up) {
            selected_ = (selected_ + 3) % 4;
        } else if (event.key.code == sf::Keyboard::Down) {
            selected_ = (selected_ + 1) % 4;
        } else if (event.key.code == sf::Keyboard::Return ||
                   event.key.code == sf::Keyboard::Space) {
            if (selected_ == 0) startGame(GameMode::TwoPlayers);
            else if (selected_ == 1) startGame(GameMode::Practice);
            else if (selected_ == 2) { showHelp_ = !showHelp_; }
            else game_.quit();
        } else if (event.key.code == sf::Keyboard::Escape) {
            game_.quit();
        }
    }

    if (event.type == sf::Event::MouseMoved) {
        sf::Vector2f mousePos(
            static_cast<float>(event.mouseMove.x),
            static_cast<float>(event.mouseMove.y)
        );

        for (int i = 0; i < 4; ++i) {
            if (buttons_[i].getGlobalBounds().contains(mousePos)) {
                selected_ = i;
                break;
            }
        }
    }

    if (event.type == sf::Event::MouseButtonPressed &&
        event.mouseButton.button == sf::Mouse::Left) {
        sf::Vector2f mousePos(
            static_cast<float>(event.mouseButton.x),
            static_cast<float>(event.mouseButton.y)
        );

        for (int i = 0; i < 4; ++i) {
            if (buttons_[i].getGlobalBounds().contains(mousePos)) {
                selected_ = i;
                if (i == 0) startGame(GameMode::TwoPlayers);
                else if (i == 1) startGame(GameMode::Practice);
                else if (i == 2) { showHelp_ = !showHelp_; }
                else game_.quit();
                break;
            }
        }
    }

    (void)window;
}

void MainMenuState::update(float deltaTime) {
    (void)deltaTime;
}

void MainMenuState::draw(sf::RenderTarget& target) {
    sf::RectangleShape background(sf::Vector2f(1200.f, 760.f));
    background.setFillColor(sf::Color(17, 75, 54));
    target.draw(background);

    sf::RectangleShape frame(sf::Vector2f(1080.f, 650.f));
    frame.setPosition(60.f, 55.f);
    frame.setFillColor(sf::Color::Transparent);
    frame.setOutlineThickness(5.f);
    frame.setOutlineColor(sf::Color(191, 145, 76));
    target.draw(frame);

    const sf::Font* font = game_.getResources().getFont("main");
    if (!font) return;

    sf::Text title("BILLIARD", *font, 66);
    title.setStyle(sf::Text::Bold);
    title.setFillColor(sf::Color(255, 245, 220));
    sf::FloatRect titleBounds = title.getLocalBounds();
    title.setOrigin(titleBounds.left + titleBounds.width / 2.f,
                    titleBounds.top + titleBounds.height / 2.f);
    title.setPosition(600.f, 190.f);
    target.draw(title);

    sf::Text subtitle("SIMULASI PERMAINAN BILLIARD", *font, 21);
    subtitle.setFillColor(sf::Color(220, 235, 220));
    sf::FloatRect subtitleBounds = subtitle.getLocalBounds();
    subtitle.setOrigin(subtitleBounds.left + subtitleBounds.width / 2.f,
                       subtitleBounds.top + subtitleBounds.height / 2.f);
    subtitle.setPosition(600.f, 255.f);
    target.draw(subtitle);

    const char* labels[4] = {
        "MAIN 2 PEMAIN", "MODE LATIHAN", "PETUNJUK", "KELUAR"
    };

    for (int i = 0; i < 4; ++i) {
        if (i == selected_) {
            buttons_[i].setFillColor(sf::Color(218, 164, 76));
        } else {
            buttons_[i].setFillColor(sf::Color(31, 105, 76));
        }
        target.draw(buttons_[i]);

        sf::Text label(labels[i], *font, 25);
        label.setStyle(sf::Text::Bold);
        label.setFillColor(i == selected_ ? sf::Color(35, 43, 35)
                                          : sf::Color::White);
        sf::FloatRect bounds = label.getLocalBounds();
        label.setOrigin(bounds.left + bounds.width / 2.f,
                        bounds.top + bounds.height / 2.f);
        label.setPosition(buttons_[i].getPosition());
        target.draw(label);
    }

    sf::Text instruction("Gunakan tombol panah dan ENTER, atau klik pilihan",
                         *font, 16);
    instruction.setFillColor(sf::Color(225, 235, 225));
    sf::FloatRect instructionBounds = instruction.getLocalBounds();
    instruction.setOrigin(instructionBounds.left + instructionBounds.width / 2.f,
                          instructionBounds.top + instructionBounds.height / 2.f);
    instruction.setPosition(600.f, 690.f);
    target.draw(instruction);

   	if (showHelp_) {
    	sf::RectangleShape panel(sf::Vector2f(520.f, 112.f));
    	panel.setOrigin(260.f, 56.f);
    	panel.setPosition(600.f, 160.f);
    	panel.setFillColor(sf::Color(8, 38, 29, 245));
    	panel.setOutlineThickness(2.f);
    	panel.setOutlineColor(sf::Color(218, 164, 76));
    	target.draw(panel);

    	std::string info =
        	"PETUNJUK: Arahkan mouse untuk membidik.\n"
        	"Atur tenaga: scroll / UP-DOWN / slider.\n"
    		"Klik meja atau SPACE untuk memukul.";

    	sf::Text infoText(info, *font, 15);
    	infoText.setFillColor(sf::Color::White);
    	infoText.setPosition(355.f, 125.f);
    	target.draw(infoText);
    }
}

PlayState::PlayState(Game& game, GameMode mode)
    : game_(game), mode_(mode),
      table_(sf::Vector2f(105.f, 150.f), sf::Vector2f(990.f, 470.f)),
      shotInProgress_(false), currentPlayer_(0), phase_(TurnPhase::Aiming),
      paused_(false), soundEnabled_(true), shotHadRailContact_(false),
      cuePreviewPosition_(390.f, 385.f), cuePreviewValid_(false), cuePlacementHintVisible_(false),
      adjustingPower_(false), aimLocked_(false),
      showHelp_(false) {
    sf::Vector2f cuePosition(390.f, 385.f);
    balls_.setupRack(table_, cuePosition);
    players_[0] = Player("Pemain 1");
    players_[1] = Player(mode == GameMode::TwoPlayers ? "Pemain 2" : "Latihan");
    cue_.aimAt(sf::Vector2f(850.f, 385.f), cuePosition);

    const unsigned int sampleRate = 44100;
    const std::size_t sampleCount = sampleRate / 12;
    std::vector<sf::Int16> samples(sampleCount);
    for (std::size_t i = 0; i < sampleCount; ++i) {
        float t = static_cast<float>(i) / sampleRate;
        float envelope = std::exp(-42.f * t);
        float wave = std::sin(2.f * 3.14159265f * 180.f * t)
                   + 0.35f * std::sin(2.f * 3.14159265f * 520.f * t);
        samples[i] = static_cast<sf::Int16>(
            std::max(-1.f, std::min(1.f, wave * envelope)) * 18000.f);
    }
    if (shotSoundBuffer_.loadFromSamples(&samples[0],
            static_cast<sf::Uint64>(samples.size()), 1, sampleRate)) {
        shotSound_.setBuffer(shotSoundBuffer_);
        shotSound_.setVolume(55.f);
    }
    resultMessage_ = "Bidik di atas meja. Klik slider / scroll untuk mengatur power dan mengunci arah; klik kanan atau L untuk membidik ulang.";
	for (int i = 0; i < 2; ++i) {
    	endButtons_[i].setSize(sf::Vector2f(240.f, 48.f));
    	endButtons_[i].setOrigin(120.f, 24.f);
    	endButtons_[i].setPosition(
        	600.f, 440.f + i * 65.f
    	);

    	endButtons_[i].setOutlineThickness(2.f);
    	endButtons_[i].setOutlineColor(sf::Color(218, 164, 76));
}
}


void PlayState::handleEvent(
    const sf::Event& event,
    sf::RenderWindow& window
) {
	
    if (phase_ == TurnPhase::GameOver) {

        if (event.type == sf::Event::KeyPressed) {

            if (event.key.code == sf::Keyboard::Return ||
                event.key.code == sf::Keyboard::Space) {

                game_.changeState(
                    std::unique_ptr<GameState>(
                        new PlayState(game_, mode_)
                    )
                );
                return;
            }

            if (event.key.code == sf::Keyboard::Escape) {
                game_.changeState(
                    std::unique_ptr<GameState>(
                        new MainMenuState(game_)
                    )
                );
                return;
            }
        }

        if (event.type == sf::Event::MouseButtonPressed &&
            event.mouseButton.button == sf::Mouse::Left) {

            sf::Vector2f mouse(
                static_cast<float>(event.mouseButton.x),
                static_cast<float>(event.mouseButton.y)
            );

            if (endButtons_[0].getGlobalBounds().contains(mouse)) {
                game_.changeState(
                    std::unique_ptr<GameState>(
                        new PlayState(game_, mode_)
                    )
                );
                return;
            }

            if (endButtons_[1].getGlobalBounds().contains(mouse)) {
                game_.changeState(
                    std::unique_ptr<GameState>(
                        new MainMenuState(game_)
                    )
                );
                return;
            }
        }

        return;
    }

    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Escape) {
            game_.changeState(
                std::unique_ptr<GameState>(
                    new MainMenuState(game_)
                )
            );
            return;
        }

        if (event.key.code == sf::Keyboard::P &&
            phase_ != TurnPhase::GameOver &&
            phase_ != TurnPhase::PlacingCueBall) {
            paused_ = !paused_;
            adjustingPower_ = false;
            return;
        }

        if (event.key.code == sf::Keyboard::M) {
            soundEnabled_ = !soundEnabled_;
            if (!soundEnabled_) shotSound_.stop();
            resultMessage_ = soundEnabled_ ? "Suara diaktifkan." : "Suara dimatikan.";
            return;
        }

        if (event.key.code == sf::Keyboard::H) {
            showHelp_ = !showHelp_;
            return;
        }

        if (event.key.code == sf::Keyboard::L &&
            !paused_ && phase_ == TurnPhase::Aiming && balls_.allStopped()) {
            aimLocked_ = !aimLocked_;
            resultMessage_ = aimLocked_
                ? "Arah bidikan dikunci. Ubah shot power tanpa menggeser arah."
                : "Arah bidikan terbuka. Gerakkan mouse di atas meja untuk membidik.";
            return;
        }

        if (!paused_ && phase_ == TurnPhase::Aiming && balls_.allStopped()) {
            if (event.key.code == sf::Keyboard::Up) {
                aimLocked_ = true;
                cue_.adjustPower(5.f);
                resultMessage_ = "Shot power: " +
                    std::to_string(static_cast<int>(cue_.getPower() + 0.5f)) +
                    "% (bidikan terkunci)";
                return;
            }
            if (event.key.code == sf::Keyboard::Down) {
                aimLocked_ = true;
                cue_.adjustPower(-5.f);
                resultMessage_ = "Shot power: " +
                    std::to_string(static_cast<int>(cue_.getPower() + 0.5f)) +
                    "% (bidikan terkunci)";
                return;
            }
            if (event.key.code == sf::Keyboard::Space) {
                takeShot();
                return;
            }
        }
    }

    if (paused_ || phase_ == TurnPhase::GameOver) return;

    if (event.type == sf::Event::MouseWheelScrolled &&
        phase_ == TurnPhase::Aiming && balls_.allStopped()) {
        aimLocked_ = true;
        cue_.adjustPower(event.mouseWheelScroll.delta * 5.f);
        resultMessage_ = "Shot power: " +
            std::to_string(static_cast<int>(cue_.getPower() + 0.5f)) +
            "% (bidikan terkunci)";
        return;
    }

    if (event.type == sf::Event::MouseMoved) {
        const sf::Vector2f mouse(
            static_cast<float>(event.mouseMove.x),
            static_cast<float>(event.mouseMove.y)
        );

        if (phase_ == TurnPhase::PlacingCueBall) {

    		cuePlacementHintVisible_ = false;
    		cuePreviewPosition_ = mouse;
    		cuePreviewValid_ = canPlaceCueBall(mouse);

    		return;
		}

        Ball* cueBall = balls_.getCueBall();
        if (phase_ == TurnPhase::Aiming && cueBall &&
            cueBall->getState() == BallState::Active && balls_.allStopped()) {
            if (adjustingPower_) {
                const sf::FloatRect slider = HUD::getPowerBarBounds();
                const float ratio = (mouse.x - slider.left) / slider.width;
                cue_.setPower(ratio * 100.f);
                resultMessage_ = "Shot power: " +
                    std::to_string(static_cast<int>(cue_.getPower() + 0.5f)) +
                    "% (arah tetap)";
            } else {
   				const sf::FloatRect slider = HUD::getPowerBarBounds();

    			if (slider.contains(mouse)) {
        			aimLocked_ = true;
    			}

    			else if (!aimLocked_ &&
             			table_.getBounds().contains(mouse)) {

        			cue_.aimAt(mouse, cueBall->getPosition());
    			}
			}
        }
    }

    if (event.type == sf::Event::MouseButtonPressed) {
        const sf::Vector2f mouse(
            static_cast<float>(event.mouseButton.x),
            static_cast<float>(event.mouseButton.y)
        );

        if (event.mouseButton.button == sf::Mouse::Right &&
    		phase_ == TurnPhase::Aiming &&
    		balls_.allStopped()) {

    		aimLocked_ = !aimLocked_;

    		resultMessage_ = aimLocked_
        		? "Arah bidikan dikunci."
        		: "Arah bidikan terbuka. Gerakkan mouse untuk membidik.";

    		return;
		}

        if (event.mouseButton.button != sf::Mouse::Left) return;

        if (phase_ == TurnPhase::PlacingCueBall) {
            if (canPlaceCueBall(mouse)) {
                balls_.getCueBall()->resetTo(mouse);
                phase_ = TurnPhase::Aiming;
                cuePreviewValid_ = false;
                cuePlacementHintVisible_ = false;
                aimLocked_ = false;
                resultMessage_ = "Bola putih berhasil ditempatkan. Lanjutkan permainan.";
            } else {
                cuePreviewPosition_ = mouse;
                cuePreviewValid_ = false;
                resultMessage_ = "POSISI TIDAK VALID: pilih area kosong, jauh dari lubang dan bola lain.";
            }
            return;
        }

        Ball* cueBall = balls_.getCueBall();
        if (phase_ == TurnPhase::Aiming && cueBall &&
            cueBall->getState() == BallState::Active && balls_.allStopped()) {
            const sf::FloatRect slider = HUD::getPowerBarBounds();
            if (slider.contains(mouse)) {
                adjustingPower_ = true;
                aimLocked_ = true;
                const float ratio = (mouse.x - slider.left) / slider.width;
                cue_.setPower(ratio * 100.f);
                resultMessage_ = "Shot power: " +
                    std::to_string(static_cast<int>(cue_.getPower() + 0.5f)) +
                    "% (arah dikunci)";
                return;
            }

            if (table_.getBounds().contains(mouse)) {

    			if (!aimLocked_)
        			cue_.aimAt(mouse, cueBall->getPosition());

    			// Eksekusi tembakan menggunakan power saat ini
    			takeShot();

    			return;
			}
        }
    }

    if (event.type == sf::Event::MouseButtonReleased &&
        event.mouseButton.button == sf::Mouse::Left) {
        if (adjustingPower_) {
            adjustingPower_ = false;
            aimLocked_ = true;
            return;
        }
    }

    (void)window;
}
void PlayState::takeShot() {
    if (paused_ || phase_ != TurnPhase::Aiming || !balls_.allStopped()) return;

    Ball* cueBall = balls_.getCueBall();
    if (!cueBall || cueBall->getState() != BallState::Active) return;

    const float power = cue_.getPower();
    if (power < 1.f) {
        resultMessage_ = "Shot power masih 0%. Naikkan tenaga sebelum menembak.";
        return;
    }

    shotResult_.reset();
    shotInProgress_ = true;
    shotHadRailContact_ = false;
    phase_ = TurnPhase::Simulating;
    adjustingPower_ = false;
    aimLocked_ = false;
    resultMessage_ = "Pukulan sedang berlangsung...";

    
    cueBall->applyImpulse(sf::Vector2f(
        cue_.getDirection().x * power * 12.5f,
        cue_.getDirection().y * power * 12.5f
    ));

    cue_.setPower(5.f);
    adjustingPower_ = false;
    aimLocked_ = false;

    if (soundEnabled_ && shotSoundBuffer_.getSampleCount() > 0) {
        shotSound_.play();
    }
}

void PlayState::resolveBallCollisions() {
    std::vector<Ball>& balls = balls_.getBalls();
    for (std::size_t i = 0; i < balls.size(); ++i) {
        Ball& a = balls[i];
        if (a.getState() == BallState::Pocketed) continue;
        for (std::size_t j = i + 1; j < balls.size(); ++j) {
            Ball& b = balls[j];
            if (b.getState() == BallState::Pocketed) continue;
            sf::Vector2f delta = b.getPosition() - a.getPosition();
            float distance2 = delta.x*delta.x + delta.y*delta.y;
            float minDistance = a.getRadius() + b.getRadius();
            if (distance2 >= minDistance*minDistance) continue;

            float distance = std::sqrt(std::max(distance2, 0.0001f));
            sf::Vector2f normal(delta.x/distance, delta.y/distance);
            float overlap = minDistance - distance;
            sf::Vector2f correction(normal.x * overlap * 0.5f,
                                    normal.y * overlap * 0.5f);
            a.setPosition(a.getPosition() - correction);
            b.setPosition(b.getPosition() + correction);

            sf::Vector2f relative = b.getVelocity() - a.getVelocity();
            float alongNormal = relative.x*normal.x + relative.y*normal.y;
            if (alongNormal < 0.f) {
                const float restitution = 0.90f;
                float impulseMagnitude = -(1.f + restitution) * alongNormal /
                    (1.f/a.getMass() + 1.f/b.getMass());
                sf::Vector2f impulse(normal.x*impulseMagnitude, normal.y*impulseMagnitude);
                a.setVelocity(a.getVelocity() -
                    sf::Vector2f(impulse.x/a.getMass(), impulse.y/a.getMass()));
                b.setVelocity(b.getVelocity() +
                    sf::Vector2f(impulse.x/b.getMass(), impulse.y/b.getMass()));

                if (shotInProgress_ && shotResult_.firstContactBall == -1) {
                    if (a.getNumber() == 0) shotResult_.firstContactBall = b.getNumber();
                    else if (b.getNumber() == 0) shotResult_.firstContactBall = a.getNumber();
                }
            }
        }
    }
}

void PlayState::detectPockets() {
    std::vector<Ball>& balls = balls_.getBalls();
    const std::vector<Pocket>& pockets = table_.getPockets();
    for (std::size_t i = 0; i < balls.size(); ++i) {
        Ball& ball = balls[i];
        if (ball.getState() == BallState::Pocketed) continue;
        for (std::size_t j = 0; j < pockets.size(); ++j) {
            sf::Vector2f delta = ball.getPosition() - pockets[j].position;
            float captureRadius = pockets[j].radius + ball.getRadius() * 0.55f;
            if (delta.x*delta.x + delta.y*delta.y <= captureRadius*captureRadius) {
                int number = ball.getNumber();
                ball.pocket();
                if (number == 0) shotResult_.cueBallPocketed = true;
                else shotResult_.pocketedBalls.push_back(number);
                break;
            }
        }
    }
}

bool PlayState::canPlaceCueBall(const sf::Vector2f& position) const {
    if (!balls_.isValidCuePosition(position, table_)) return false;
    if (table_.isNearPocketOpening(position, 11.f)) return false;
    const std::vector<Ball>& all = balls_.getBalls();
    for (std::size_t i = 1; i < all.size(); ++i) {
        if (all[i].getState() == BallState::Pocketed) continue;
        sf::Vector2f d = all[i].getPosition() - position;
        float minDistance = all[i].getRadius() + 11.f;
        if (d.x*d.x + d.y*d.y < minDistance*minDistance) return false;
    }
    return true;
}

void PlayState::switchTurn() {
    if (mode_ == GameMode::TwoPlayers) currentPlayer_ = 1 - currentPlayer_;
}

void PlayState::finishShot() {
    shotInProgress_ = false;
    phase_ = TurnPhase::Aiming;
    aimLocked_ = false;
    const bool scratch = shotResult_.cueBallPocketed;
    const int first = shotResult_.firstContactBall;
    const bool noContact = first == -1;
    bool wrongFirstContact = false;

    if (first > 0 && mode_ == GameMode::TwoPlayers) {
        BallGroup own = players_[currentPlayer_].getGroup();
        if (first == 8) {
            wrongFirstContact = own == BallGroup::None || balls_.countRemaining(own) > 0;
        } else if (own != BallGroup::None) {
            Ball* firstBall = balls_.getBallByNumber(first);
            if (firstBall) {
                wrongFirstContact =
                    (own == BallGroup::Solid && firstBall->getType() != BallType::Solid) ||
                    (own == BallGroup::Stripe && firstBall->getType() != BallType::Stripe);
            }
        }
    }

    bool foul = scratch || noContact || wrongFirstContact ||
                (shotResult_.pocketedBalls.empty() && !shotHadRailContact_);
    			if (mode_ == GameMode::Practice) {
        			if (scratch) {
            		phase_ = TurnPhase::PlacingCueBall;
            		cuePlacementHintVisible_ = true;
            		resultMessage_ =
                		"Bola putih masuk. Tempatkan kembali (Ball in Hand).";
        		}
        		else if (shotResult_.hasPocketed(8)) {
            		resultMessage_ =
                		"Bola 8 masuk. Mode Latihan tetap berjalan.";
        		}
        		else if (!shotResult_.pocketedBalls.empty()) {
            		resultMessage_ =
                		"Bola masuk: " +
                		std::to_string(shotResult_.pocketedBalls.size()) +
                		". Lanjutkan latihan.";
        		}
        		else {
            		resultMessage_ =
                		"Pukulan selesai. Lanjutkan latihan.";
        		}

			for (std::size_t i = 0;
    		i < shotResult_.pocketedBalls.size(); ++i) {
   				players_[0].addPocketedBall();
		}	
        return;
    }

   if (shotResult_.hasPocketed(8)) {

    BallGroup own = players_[currentPlayer_].getGroup();

    bool cleared = own != BallGroup::None &&
                   balls_.countRemaining(own) == 0;

    if (!foul && cleared) {

        winnerName_ = players_[currentPlayer_].getName();

    } else {

        winnerName_ = players_[1 - currentPlayer_].getName();

    }

    resultMessage_ = winnerName_ + " menang!";

    phase_ = TurnPhase::GameOver;
    return;
}

    if (mode_ == GameMode::TwoPlayers) {
        if (players_[currentPlayer_].getGroup() == BallGroup::None &&
            !shotResult_.pocketedBalls.empty() && !foul) {
            Ball* firstPocketed = balls_.getBallByNumber(shotResult_.pocketedBalls[0]);
            if (firstPocketed) {
                BallGroup group = firstPocketed->getType() == BallType::Solid
                    ? BallGroup::Solid : BallGroup::Stripe;
                players_[currentPlayer_].assignGroup(group);
                players_[1-currentPlayer_].assignGroup(
                    group == BallGroup::Solid ? BallGroup::Stripe : BallGroup::Solid);
            }
        }
    }

    for (std::size_t i = 0; i < shotResult_.pocketedBalls.size(); ++i)
        players_[currentPlayer_].addPocketedBall();
        
    bool pocketedOwnBall = false;

	BallGroup ownGroup = players_[currentPlayer_].getGroup();

	for (std::size_t i = 0;
    	 i < shotResult_.pocketedBalls.size(); ++i) {

    	Ball* ball = balls_.getBallByNumber(
        	shotResult_.pocketedBalls[i]
    	);

    	if (ball &&
        	((ownGroup == BallGroup::Solid &&
          		ball->getType() == BallType::Solid) ||
         	(ownGroup == BallGroup::Stripe &&
          		ball->getType() == BallType::Stripe))) {

        	pocketedOwnBall = true;
        	break;
    	}
	}

    if (foul) {
        resultMessage_ = scratch ? "FOUL: bola putih masuk. Tempatkan kembali (Ball in Hand)." :
            (noContact ? "FOUL: bola putih tidak mengenai bola objek." :
             (wrongFirstContact ? "FOUL: kontak pertama mengenai kelompok lawan." :
              "FOUL: tidak ada bola masuk atau menyentuh dinding."));
        if (mode_ == GameMode::TwoPlayers) switchTurn();
		phase_ = TurnPhase::PlacingCueBall;
		cuePlacementHintVisible_ = true;
		resultMessage_ += " Ball in Hand! Klik area kosong untuk menempatkan bola putih.";
        
   } else if (pocketedOwnBall) {

    	resultMessage_ = "Bola milik pemain masuk: " +
        	std::to_string(shotResult_.pocketedBalls.size()) +
        	". Giliran tetap: " +
        	players_[currentPlayer_].getName();

	} else {

    	resultMessage_ = "Tidak ada bola milik sendiri yang masuk. Giliran berpindah.";

    	if (mode_ == GameMode::TwoPlayers) {
        	switchTurn();
    	}
	}
}

void PlayState::update(float deltaTime) {
    if (paused_ || phase_ == TurnPhase::GameOver ||
        phase_ == TurnPhase::PlacingCueBall) return;

    std::vector<Ball>& balls = balls_.getBalls();
    const sf::FloatRect& bounds = table_.getBounds();

    for (std::size_t i = 0; i < balls.size(); ++i) {
        Ball& ball = balls[i];
        if (ball.getState() == BallState::Pocketed) continue;
        ball.update(deltaTime);
        sf::Vector2f position = ball.getPosition();
        sf::Vector2f velocity = ball.getVelocity();
        float radius = ball.getRadius();

        if (position.x - radius < bounds.left) {
            position.x = bounds.left + radius;
            velocity.x = std::abs(velocity.x) * 0.82f;
            if (shotInProgress_) shotHadRailContact_ = true;
        } else if (position.x + radius > bounds.left + bounds.width) {
            position.x = bounds.left + bounds.width - radius;
            velocity.x = -std::abs(velocity.x) * 0.82f;
            if (shotInProgress_) shotHadRailContact_ = true;
        }
        if (position.y - radius < bounds.top) {
            position.y = bounds.top + radius;
            velocity.y = std::abs(velocity.y) * 0.82f;
            if (shotInProgress_) shotHadRailContact_ = true;
        } else if (position.y + radius > bounds.top + bounds.height) {
            position.y = bounds.top + bounds.height - radius;
            velocity.y = -std::abs(velocity.y) * 0.82f;
            if (shotInProgress_) shotHadRailContact_ = true;
        }
        ball.setPosition(position);
        ball.setVelocity(velocity);
    }

    resolveBallCollisions();
    detectPockets();
    if (shotInProgress_ && balls_.allStopped()) finishShot();
}

void PlayState::draw(sf::RenderTarget& target) {
    const sf::Font* font = game_.getResources().getFont("main");
    table_.draw(target);
    balls_.draw(target, font);

    if (phase_ == TurnPhase::PlacingCueBall) {
        sf::CircleShape preview(11.f);
        preview.setOrigin(11.f, 11.f);
        preview.setPosition(cuePreviewPosition_);
        preview.setFillColor(cuePreviewValid_ ? sf::Color(245,245,238,145) : sf::Color(230,65,65,145));
        preview.setOutlineThickness(2.f);
        preview.setOutlineColor(cuePreviewValid_ ? sf::Color(90,255,150) : sf::Color(255,90,90));
        target.draw(preview);
    }

    const Ball* cueBall = balls_.getCueBall();
    if (cueBall && cueBall->getState() == BallState::Active &&
        balls_.allStopped() && phase_ == TurnPhase::Aiming && !paused_) {
        cue_.drawAimGuide(target, cueBall->getPosition(), cueBall->getRadius(),
                          table_.getBounds(), balls_.getBalls());
        cue_.draw(target, cueBall->getPosition(), cueBall->getRadius());
    }

    const float displayedPower = cue_.getPower();
    hud_.setMessage(resultMessage_);
    hud_.draw(target, font, players_, currentPlayer_, mode_, phase_,
              displayedPower, balls_.getBalls(), paused_, soundEnabled_, aimLocked_);

if (font && phase_ == TurnPhase::PlacingCueBall &&
    cuePlacementHintVisible_) {

    sf::Text hint(
        "Pilih posisi kosong untuk bola putih",
        *font,
        18
    );

    hint.setFillColor(sf::Color::White);
    hint.setOutlineColor(sf::Color(0, 0, 0, 200));
    hint.setOutlineThickness(2.f);

    sf::FloatRect bounds = hint.getLocalBounds();

    hint.setOrigin(
        bounds.left + bounds.width / 2.f,
        bounds.top + bounds.height / 2.f
    );

    hint.setPosition(600.f, 180.f);

    target.draw(hint);
}

    if (font && (paused_ || showHelp_)) {
        sf::RectangleShape overlay(sf::Vector2f(620.f, 210.f));
        overlay.setOrigin(310.f, 105.f);
        overlay.setPosition(600.f, 380.f);
        overlay.setFillColor(sf::Color(8,28,22,235));
        overlay.setOutlineThickness(3.f);
        overlay.setOutlineColor(sf::Color(218,164,76));
        target.draw(overlay);
        std::string text = paused_
    ? "PERMAINAN DIJEDA\nTekan P untuk melanjutkan\nH: Petunjuk   M: Suara   ESC: Menu"
    : "PETUNJUK BERMAIN\nGerakkan mouse di meja untuk membidik.\nKlik slider, scroll, atau UP/DOWN untuk mengatur tenaga.\nKlik kanan / L untuk membuka atau mengunci bidikan.\nKlik kiri meja atau SPACE untuk menembak.\nSaat Ball in Hand, arahkan ke posisi hijau dan klik.";
        sf::Text label(text, *font, 18);
        label.setFillColor(sf::Color::White);
        label.setPosition(330.f, 315.f);
        target.draw(label);
    }
    
if (phase_ == TurnPhase::GameOver && font) {

    sf::RectangleShape overlay(
        sf::Vector2f(1200.f, 760.f)
    );

    overlay.setFillColor(sf::Color(0, 0, 0, 185));
    target.draw(overlay);

    sf::RectangleShape panel(
        sf::Vector2f(500.f, 330.f)
    );

    panel.setOrigin(250.f, 165.f);
    panel.setPosition(600.f, 380.f);
    panel.setFillColor(sf::Color(17, 55, 40));
    panel.setOutlineThickness(3.f);
    panel.setOutlineColor(sf::Color(218, 164, 76));

    target.draw(panel);

    sf::Text title(
        winnerName_ + " MENANG!",
        *font,
        36
    );

    title.setStyle(sf::Text::Bold);
    title.setFillColor(sf::Color(245, 205, 115));

    sf::FloatRect titleBounds = title.getLocalBounds();

    title.setOrigin(
        titleBounds.left + titleBounds.width / 2.f,
        titleBounds.top + titleBounds.height / 2.f
    );

    title.setPosition(600.f, 300.f);
    target.draw(title);

    sf::Text subtitle(
        "PERTANDINGAN SELESAI",
        *font,
        16
    );

    subtitle.setFillColor(sf::Color(220, 235, 220));

    sf::FloatRect subBounds = subtitle.getLocalBounds();

    subtitle.setOrigin(
        subBounds.left + subBounds.width / 2.f,
        subBounds.top + subBounds.height / 2.f
    );

    subtitle.setPosition(600.f, 365.f);
    target.draw(subtitle);

    const char* labels[2] = {
        "MAIN LAGI",
        "KELUAR"
    };

    for (int i = 0; i < 2; ++i) {

        endButtons_[i].setFillColor(
            i == 0
            ? sf::Color(218, 164, 76)
            : sf::Color(31, 105, 76)
        );

        target.draw(endButtons_[i]);

        sf::Text buttonText(
            labels[i],
            *font,
            19
        );

        buttonText.setStyle(sf::Text::Bold);

        buttonText.setFillColor(sf::Color::White);

        sf::FloatRect bounds = buttonText.getLocalBounds();

        buttonText.setOrigin(
            bounds.left + bounds.width / 2.f,
            bounds.top + bounds.height / 2.f
        );

        buttonText.setPosition(endButtons_[i].getPosition());

        target.draw(buttonText);
    }
}
}

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Config.h"
#include "Game.h"
#include <memory>

//-----------------------------------------------------------------------------------------------------------
int main()
{
	using namespace Snake;

	bool isKeysPressed = false;
	sf::Keyboard::Key pressedKey = sf::Keyboard::Unknown;
	State currentState = State::Undefined;
	int seed = (int)time(nullptr);
	srand(seed);
	sf::Event event;

	// Init window
	sf::RenderWindow window(sf::VideoMode(SCREEN_WIDTH, SCREEN_HEIGHT), "Snake game!");

	// Game initialization
	Game game;

	InitGame(game);
	InitRecordsList(game);
	InitUI(game.ui, game);
	InitSound(game.audio, game);
	
	// Init game clocks
	sf::Clock gameClock;
	float lastTime = gameClock.getElapsedTime().asSeconds();

	// Main loop
	while (window.isOpen())
	{
		// Reduce framerate to not spam CPU and GPU
		sf::sleep(sf::milliseconds(16));

		// Calculate time delta
		float currentTime = gameClock.getElapsedTime().asSeconds();
		float deltaTime = currentTime - lastTime;
		lastTime = currentTime;

		// Read events
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
			{
				window.close();
				break;
			}
			if (event.type == sf::Event::KeyPressed)
			{
				pressedKey = event.key.code;
			}
			if (event.type == sf::Event::KeyReleased && event.key.code == pressedKey)
			{
				isKeysPressed = false;

			}
		}

		// Check game states
		switch (game.state)
		{
		case State::MainMenu:
		{
			if (currentState != game.state)
			{
				DrawMainMenu(game, window);
				PlaySound(game, game.audio.intro);
				currentState = game.state;
			}
			if (HandlerInputMenu(game, isKeysPressed))
			{
				DrawMainMenu(game, window);
				isKeysPressed = true;
			}

			break;
		}
		case State::InProgress:
		{
			currentState = game.state;
			HandleInputInGame(game);
			UpdateGame(game, deltaTime);
			RefreshSnake(game, deltaTime);
			DrawGame(game, window);
			break;
		}
		case State::Paused:
		{
			if (currentState != game.state)
			{
				DrawPauseMenu(game, window);
				PlaySound(game, game.audio.pause);
				currentState = game.state;
			}
			if (HandlerInputPause(game, isKeysPressed))
			{
				isKeysPressed = true;
				DrawGame(game, window);
				DrawPauseMenu(game, window);
			}
			break;
		}
		case State::GameOver:
		{
			CleareEventMap(game);
			RemoveSnake(game);

			if (currentState != game.state)
			{
				if (IsSetNewRecord(game))
				{
					game.ui.menuStack.push({ MenuStates::SetName, POP_MENU_WITH_CHOICE, sizeof(POP_MENU_WITH_CHOICE) / sizeof(POP_MENU_WITH_CHOICE[0] ), 0 } );
					game.ui.menuPointer = 0;
					RefreshRecordList(game);
				}
				else
				{
					game.ui.menuStack.push({ MenuStates::GameOver, GAME_OVER_ITEMS, sizeof(GAME_OVER_ITEMS) / sizeof(GAME_OVER_ITEMS[0]), 0 } );
					game.ui.menuPointer = 0;
				}
				DrawGameOverMenu(game, window);
				PlaySound(game, game.audio.death);
				currentState = game.state;
			}
			if (HandleInputOnGameEnded(game, isKeysPressed, event) )
			{
				isKeysPressed = true;
				DrawGameOverMenu(game, window);
			}
			break;
		}
		case State::ExitGame:
		{
			ExitFromGame(window);
			break;
		}
		}
	}
	return 0;
}

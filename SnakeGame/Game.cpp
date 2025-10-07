#include "Game.h"
#include <cassert>
#include <bitset>


namespace Snake
{
	//-----------------------------------------------------------------------------------------------------------
	void InitGame(Game& game)
	{
		assert(game.headTexture.loadFromFile(RESOURCES_PATH + "Snake/Head.png") );
		assert(game.bodyLineTexture.loadFromFile(RESOURCES_PATH + "Snake/BodyLine.png"));
		assert(game.bodyTurnTexture.loadFromFile(RESOURCES_PATH + "Snake/BodyTurn.png"));
		assert(game.tailTexture.loadFromFile(RESOURCES_PATH + "Snake/Tail.png"));
		assert(game.appleTexture.loadFromFile(RESOURCES_PATH + "\\gameApple.png") );
		assert(game.rockTexture.loadFromFile(RESOURCES_PATH + "\\Rock.png") );
		assert(game.mainMenueTexture.loadFromFile(RESOURCES_PATH + "\\menuApple.png") );
		assert(game.font.loadFromFile(RESOURCES_PATH + "Fonts/Roboto-Regular.ttf") );
		assert(game.eatAppleWave.loadFromFile(RESOURCES_PATH + "AppleEat.wav") );
		assert(game.deathWave.loadFromFile(RESOURCES_PATH + "Death.wav") );
		assert(game.introWave.loadFromFile(RESOURCES_PATH + "Intro.wav") );
		assert(game.pauseWave.loadFromFile(RESOURCES_PATH + "Pause.wav") );

		game.background.setSize(sf::Vector2f(SCREEN_WIDTH, SCREEN_HEIGHT) );
		game.background.setFillColor(sf::Color::Black);
		game.background.setPosition(0.f, 0.f);
		game.gameSettings = 0b11;
		game.state = State::MainMenu;

		InitGrid(game);

	}
	//-----------------------------------------------------------------------------------------------------------
	void StartGame(Game& game)
	{
		RemoveApple(game.specialApple, game);

		game.rocks = std::unique_ptr<Rock[]>(new Rock[game.rocksInField]);

		InitSnake(game.player, game);
		InitApple(game.simpleApple, game, Eat);

		game.score = 0;
		game.scoreAdded = int(game.difficulty) * 2;
		game.rocksInField = 0;
		game.state = State::InProgress;
	}
	//-----------------------------------------------------------------------------------------------------------
	void SetGameOver(Game& game)
	{
		game.state = State::GameOver;
	}
	//-----------------------------------------------------------------------------------------------------------
	void ExitFromGame(sf::RenderWindow& window)
	{
		window.close();
	}
	//-----------------------------------------------------------------------------------------------------------
	void EatApple(Game& game, int appleIndex)
	{
		std::unique_ptr<Rock[]> newRocks;
		const int addedRocks = 1;
		RemoveIndexToEventMap(game, appleIndex);
		InitApple(game.simpleApple, game, Eat);
		PlaySound(game, game.audio.eat);
		game.player.needAddSegment = true;
		game.score += game.scoreAdded;

		// Added rocks in array 
		newRocks = std::unique_ptr<Rock[]>(new Rock[game.rocksInField + addedRocks] );
		std::copy(game.rocks.get(), game.rocks.get() + game.rocksInField, newRocks.get() );

		++game.rocksInField;
		InitRock(newRocks[game.rocksInField - 1], game);
		game.rocks = std::move(newRocks);
	}
	//-----------------------------------------------------------------------------------------------------------
	void EatSpecialApple(Game& game, int appleIndex, IndexEvents event)
	{
		PlaySound(game, game.audio.eat);
		switch (event)
		{
		case ScoreUp:
		{
			game.score += game.scoreAdded * 5;
			break;
		}
		case Poison:
		{
			game.player.toEndDobleSpeedSteps = PENALTY_STEPS;
			break;
		}
		case Disorient:
		{
			game.player.toEndDisorientationSteps = PENALTY_STEPS;
			break;
		}
		}
		RemoveApple(game.specialApple, game);
	}
	//-----------------------------------------------------------------------------------------------------------
	void UpdateGame(Game& game, float deltaTime)
	{
		const int appleEventCount = 3;

		if (!CheckIndexForFree(game, game.player.segments[0].index) )
		{
			switch (GetEventMapValue(game, game.player.segments[0].index))
			{
			case Eat:
			{
				// Find player collisions with apples
				EatApple(game, game.player.segments[0].index);
				break;
			}
			case Body:
			{
				// Find player collisions with self
				SetGameOver(game);
				break;
			}
			case Wall:
			{
				// Find player collisions with rocks
				SetGameOver(game);
				break;
			}
			case ScoreUp:
			{
				// Find player collisions with apples
				EatSpecialApple(game, game.player.segments[0].index, ScoreUp);
				break;
			}
			case Poison:
			{
				// Find player collisions with self
				EatSpecialApple(game, game.player.segments[0].index, Poison);
				break;
			}
			case Disorient:
			{
				// Find player collisions with rocks
				EatSpecialApple(game, game.player.segments[0].index, Disorient);
				break;
			}
			}
		}
		if (game.toSpecialAppleSpawn < SPETIAL_APPLE_TIME / game.difficulty)
		{
			game.toSpecialAppleSpawn += deltaTime;
		}
		else
		{
			game.toSpecialAppleSpawn = 0.0f;
			game.isSpecialAppleInField = !game.isSpecialAppleInField;
			if (game.isSpecialAppleInField)
			{
				InitApple(game.specialApple, game, static_cast<IndexEvents>((rand() % appleEventCount) + 1 ) );
			}
			else
			{
				RemoveApple(game.specialApple, game);
			}
		}
	}
	//-----------------------------------------------------------------------------------------------------------
	void DrawGame(Game& game, sf::RenderWindow& window)
	{
		window.clear();
		window.draw(game.background);
		DrawSnake(game.player, window);
		DrawApple(game.simpleApple, window, game);
		if (game.isSpecialAppleInField)
		{
			DrawApple(game.specialApple, window, game);
		}
		for (int i = 0; i < game.rocksInField; ++i)
		{
			DrawRock(game.rocks[i], window);
		}
		DrawGameUI(game, window);

		window.display();
	}
	//-----------------------------------------------------------------------------------------------------------
	void ChangeGameSettings(Game& game, SettingsMode settingMode)
	{

		// Set game settings
		if (game.gameSettings & static_cast<uint32_t>(settingMode) )
		{
			game.gameSettings &= ~static_cast<uint32_t>(settingMode);
		}
		else
		{
			game.gameSettings |= static_cast<uint32_t>(settingMode);
		}
	}
	//-----------------------------------------------------------------------------------------------------------
	void ChangeGameDifficulty(Game& game, GameDifficultyLevel difficulty)
	{
		game.difficulty = difficulty;
	}
}

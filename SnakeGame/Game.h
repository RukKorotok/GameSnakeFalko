#pragma once

#include <iostream>
#include <unordered_map>
#include <memory>
#include <algorithm>
#include <vector>
#include "SFML/Audio.hpp"
#include "Config.h"
#include "Math.h"
#include "UI.h"
#include "Player.h"
#include "Apple.h"
#include "Rock.h"
#include "Sound.h"
#include "InputHandlers.h"
#include "Grid.h"

namespace Snake
{
	enum class State
	{
		Undefined = 0,
		MainMenu,
		InProgress,
		Paused,
		GameOver,
		ExitGame
	};

	enum class SettingsMode
	{
		SoundOn = 1 << 0,
		MusicOn = 1 << 1,
	};

	struct Game
	{
		// Game objects
		UI ui;
		Snake player;
		Grid grid;
		sf::RenderWindow window;

		float startTime = 0.0f;
		int scoreAdded = 1;
		int rocksInField = 0;
		float toSpecialAppleSpawn = 0.0f;
		bool isSpecialAppleInField = false;
		Apple simpleApple;
		Apple specialApple;
		std::unique_ptr<Rock[]> rocks;

		// Global game data
		int score = 0;
		State state = State::MainMenu;
		uint32_t gameSettings = 0b11;
		GameDifficultyLevel difficulty = Medium;
		sf::RectangleShape background;

		// Resources
		sf::Font font;
		sf::Texture headTexture;
		sf::Texture bodyLineTexture;
		sf::Texture bodyTurnTexture;
		sf::Texture tailTexture;
		sf::Texture rockTexture;
		sf::Texture appleTexture;
		sf::Texture mainMenueTexture;
		sf::SoundBuffer eatAppleWave;
		sf::SoundBuffer deathWave;
		sf::SoundBuffer introWave;
		sf::SoundBuffer pauseWave;
		Audio audio;

	};

	void InitGame(Game& game);
	void StartGame(Game& game);
	void SetGameOver(Game& game);
	void ExitFromGame(sf::RenderWindow& window);
	void EatApple(Game& game, int appleIndex);
	void EatSpecialApple(Game& game, int appleIndex, IndexEvents event);
	void UpdateGame(Game& game, float deltaTime);
	void DrawGame(Game& game, sf::RenderWindow& window);
	void ChangeGameSettings(Game& game, SettingsMode settingMode);
	void ChangeGameDifficulty(Game& game, GameDifficultyLevel difficulty);
}

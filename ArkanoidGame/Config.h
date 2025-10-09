#pragma once

#include <string>
#include <map>
#include "SFML/Graphics.hpp"

namespace Snake
{	
	enum MenuStates
	{
		MainMenu = 0,
		DifficultyLevel,
		RecordsList,
		Settings,
		Pause,
		SetName,
		GameOver
	};

	enum UIEvents
	{
		GameStart = 0,
		GoBack,
		InMainMenu,
		CloseGame,
		GoToMainManu,
		GoToDifficultyLevel,
		GoToSettings,
		SetSound,
		SetMusic,
		SetEasyDifficulty,
		SetNotEasyDifficulty,
		SetMediumDifficulty,
		SetNotMediumDifficulty,
		SetHardDifficulty,
		AcceptSubMenu,
		OpenSubMenu,
		OpenRecordList,
		ClosePopUpMenu
	};

	enum GameDifficultyLevel
	{
		Easy = 1,
		NotEasy,
		Medium,
		NotMedium,
		Hard
	};

	// Resources path
	const std::string RESOURCES_PATH = "Resources/";

	// Titles
	const int MENU_POINTS_MAX_SIZE = 6;
	const int POP_MENU_POINTS_MAX_SIZE = 2;
	const std::string SCORE_TITLE = "Score: ";
	const std::string INPUT_TITLE = "Inter name: ";
	const std::pair<std::string, UIEvents> MAIN_MENU_ITEMS[] = {
		{"Start game", GameStart},
		{"Difficulty level", GoToDifficultyLevel},
		{"Records list", OpenRecordList},
		{"Settings", GoToSettings},
		{"Exit", CloseGame}
	};
	const std::pair<std::string, UIEvents> SETTINGS_ITEMS[] = {
		{"Sound", SetSound},
		{"Music", SetMusic},
		{"Back", GoBack}
	};
	const std::pair<std::string, UIEvents> DIFFICULTY_LEVEL_ITEMS[] = {
		{"Easy", SetEasyDifficulty},
		{"Heavier than simple", SetNotEasyDifficulty},
		{"Medium", SetMediumDifficulty},
		{"Heavier than middle", SetNotMediumDifficulty},
		{"Hard", SetHardDifficulty},
		{"Back", GoBack}
	};
	const std::pair<std::string, UIEvents> POP_PAUSE_ITEMS[] = {
		{"Resume game", GoBack},
		{"In main menu", InMainMenu}
	};
	const std::pair<std::string, UIEvents> GAME_OVER_ITEMS[] = {
		{"In main menu", InMainMenu},
		{"Exit", CloseGame}
	};
	const std::pair <std::string, UIEvents> POP_MENU_WITH_CHOICE[] = {
		{ "Yes", AcceptSubMenu},
		{"NO", GoBack}
	};
	const std::pair <std::string, UIEvents> POP_MENU_ONE_ITEM[] = {
		{"Back", GoBack}
	};
	const std::map<MenuStates, std::string> MENU_TITLES = {
		{MenuStates::MainMenu, "Snake"},
		{Settings, "Settings"},
		{DifficultyLevel, "Difficulty level"},
		{SetName, "Enter name"},
		{Pause, "Pause" },
		{GameOver,  "Game over"}
	};

	const std::string OPPONENTS_NAMES_ITEMS[] = { "Dave", "Carol", "Bob", "Alice" };
	const std::string PLAYER_NAME = "Player";
	
	// Game config
	const int SCREEN_WIDTH = 800;
	const int SCREEN_HEIGHT = 600;
	const float INITIAL_STEP_TIME = 0.3f; 
	const float SPETIAL_APPLE_TIME = 20.0f;
	const float CELL_SIZE = 20.0f;
	const int TEXT_SIZE = 24;
	const int MAX_OPPONENTS_SCORE = 50;
	const int SNAKE_START_SIZE = 5;
	const int PENALTY_STEPS = 20;
	const float START_DELAY = 3.0f;

	// Inputs config
	const sf::Keyboard::Key UP_DIRECTION = sf::Keyboard::Key::W;
	const sf::Keyboard::Key DOWN_DIRECTION = sf::Keyboard::Key::S;
	const sf::Keyboard::Key LEFT_DIRECTION = sf::Keyboard::Key::A;
	const sf::Keyboard::Key RIGHT_DIRECTION = sf::Keyboard::Key::D;
	const sf::Keyboard::Key PAUSE = sf::Keyboard::Key::P;
	const sf::Keyboard::Key ENTER = sf::Keyboard::Key::Enter;
	const sf::Keyboard::Key GO_BACK = sf::Keyboard::Key::B;
}

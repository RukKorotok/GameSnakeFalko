#pragma once

#include <SFML/Graphics.hpp>
#include <stack>
#include "Config.h"
#include "Math.h"

namespace Snake
{

	struct ParticipantString
	{
		std::string participant = "player";
		int score = 0;
		sf::Text listText;
	};

	struct MenuStateInfo
	{
		MenuStates state;
		const std::pair<std::string, UIEvents>* menuItems;

		int pointsCount = 0;
		int previewPointer = 0;
	};

	struct UI
	{
		sf::Vector2f position;
		Direction direction = Direction::Right;
		sf::Sprite mainMenuSprite;

		sf::Text gameText;
		sf::Text timeInGameText;
		sf::Text pauseText;
		sf::Text menuTitleText;
		sf::Text menuPointsTexts[MENU_POINTS_MAX_SIZE];
		sf::Text popMenuText[POP_MENU_POINTS_MAX_SIZE];
		sf::Text nameInputText;
		std::map<int, ParticipantString> recordListText;

		sf::RectangleShape checkboxesFraims[MENU_POINTS_MAX_SIZE];
		sf::RectangleShape checkboxes[MENU_POINTS_MAX_SIZE];
		sf::RectangleShape popUpBackground;

		std::stack<MenuStateInfo> menuStack;
		int menuPointer = 0;
		bool drawPopUpMenu = false;
		UIEvents popMenuAction;
		std::string inputString;
	};

	const float CHECKBOX_SIZE = 25.0f;
	const float SUB_MENU_INDENTATION = SCREEN_WIDTH * 0.6f;

	struct Game;

	void InitSprite(sf::Sprite& sprite, const sf::Texture& texture, float heightMulty, float widthMulty);
	void InitShape(sf::RectangleShape& shape, float shapeSizeX, float shapeSizeY, float sizeMulty, const sf::Color& color, float height, float width);
	void InitText(sf::Text& text, const sf::Font& font, const std::string title, const sf::Color& color, const float height, const float width);
	void InitRecordsList(Game& game);
	void RefreshRecordList(Game& game);
	bool IsSetNewRecord(Game& game);

	void InitUI(UI& ui, const Game& game);
	void DrawMainMenu(Game& game, sf::RenderWindow& window);
	void DrawPauseMenu(Game& game, sf::RenderWindow& window);
	void DrawGameOverMenu(Game& game, sf::RenderWindow& window);
	void DrawGameUI(Game& game, sf::RenderWindow& window);

	void SetStringInText(sf::Text& text, std::string string);
	void SetShapeColor(sf::RectangleShape& shape, const sf::Color& color);
	void SetTextColor(sf::Text& text, const sf::Color& color);
}

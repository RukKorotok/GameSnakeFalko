#include "UI.h"
#include "Game.h"

namespace Snake
{
	//-----------------------------------------------------------------------------------------------------------
	void InitSprite(sf::Sprite& sprite, const sf::Texture& texture, float heightMulty, float widthMulty)
	{
		float mainMenueSpriteSize = SCREEN_HEIGHT * 0.9f;
		float textXIndentation = SCREEN_WIDTH - 400.0f;

		sprite.setTexture(texture);
		SetSpriteSize(sprite, mainMenueSpriteSize, mainMenueSpriteSize);
		SetSpriteRelativeOrigin(sprite, 0.5f, 0.5f);
		sprite.setPosition(SCREEN_HEIGHT * heightMulty, SCREEN_WIDTH * widthMulty);
	}
	//-----------------------------------------------------------------------------------------------------------
	void InitShape(sf::RectangleShape& shape, float shapeSizeX, float shapeSizeY, float sizeMulty, const sf::Color& color, float height, float width)
	{
		float shapeSize = CHECKBOX_SIZE * sizeMulty;

		shape.setOrigin(shapeSizeX * 0.5f, shapeSizeY * 0.5f);
		shape.setSize({ shapeSizeX * sizeMulty, shapeSizeY * sizeMulty });
		shape.setPosition(height, width);
		shape.setFillColor(color);
	}
	//-----------------------------------------------------------------------------------------------------------
	void InitText(sf::Text& text, const sf::Font& font, const std::string title, const sf::Color& color, const float heigh, const float width)
	{
		text.setFont(font);
		text.setCharacterSize(TEXT_SIZE - 5);
		text.setString(title);
		text.setFillColor(color);
		text.setPosition(heigh, width);
	}
	//-----------------------------------------------------------------------------------------------------------
	void InitRecordsList(Game& game)
	{
		int score = 0;
		ParticipantString participantString;
		const int recordListLenght = sizeof(OPPONENTS_NAMES_ITEMS) / sizeof(OPPONENTS_NAMES_ITEMS[0]);
		std::pair<std::string, int> tempList[recordListLenght];

		//Generate opponents score
		for (int i = 0; i < recordListLenght; ++i)
		{
			score = rand() % MAX_OPPONENTS_SCORE + 1;
			tempList[i] = { OPPONENTS_NAMES_ITEMS[i], score };
		}

		//Sort
		std::sort(tempList, tempList + recordListLenght, [](const std::pair<std::string, int>& a, const std::pair<std::string, int>& b)
			{
				return a.second > b.second;
			});

		//Add list map
		for (int i = 0; i < recordListLenght; i++)
		{
			InitText(participantString.listText, game.font, tempList[i].first, sf::Color::Yellow, SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * (0.20f + float(i) * 0.03f));
			SetStringInText(participantString.listText, std::to_string(i + 1) + "  " + tempList[i].first + " --- " + std::to_string(tempList[i].second));
			participantString.participant = tempList[i].first;
			participantString.score = tempList[i].second;

			game.ui.recordListText[i] = participantString;
		}
	}
	//-----------------------------------------------------------------------------------------------------------
	void RefreshRecordList(Game& game)
	{
		const int recordList = int(game.ui.recordListText.size()) + 1;
		int i = 0;
		int j = 0;
		std::vector<ParticipantString> tempList;
		tempList.resize(recordList);
		ParticipantString insertValue;

		// Get values
		for (const std::pair<int, ParticipantString> pair : game.ui.recordListText)
		{
			tempList[i] = pair.second;
			++i;
		}
		insertValue.participant = PLAYER_NAME;
		insertValue.score = game.score;
		tempList[i] = insertValue;

		game.ui.recordListText.clear();

		//Insertion sort
		for (i = 1; i < recordList; ++i)
		{
			insertValue = tempList[i];
			j = i - 1;

			while (j >= 0 && tempList[j].score < insertValue.score)
			{
				tempList[j + 1] = tempList[j];
				j = j - 1;
			}
			tempList[j + 1] = insertValue;
		}

		// Record list filling
		for (i = 0; i < recordList; ++i)
		{
			InitText(tempList[i].listText, game.font, tempList[i].participant, sf::Color::Yellow, SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * (0.20f + float(i) * 0.03f));
			SetStringInText(tempList[i].listText, std::to_string(i + 1) + "  " + tempList[i].participant + " --- " + std::to_string(tempList[i].score));
			game.ui.recordListText[i] = tempList[i];
		}
	}
	//-----------------------------------------------------------------------------------------------------------
	bool IsSetNewRecord(Game& game)
	{
		return game.score > game.ui.recordListText.find(0)->second.score;
	}
	//-----------------------------------------------------------------------------------------------------------
	void InitUI(UI& ui, const Game& game)
	{
		int i = 0;
		float mainMenueSpriteSize = SCREEN_HEIGHT * 0.9f;
		float menuIndentation = SCREEN_WIDTH - 250.0f;
	

		// Inin default menu parameter
		ui.menuStack.push( {MainMenu, MAIN_MENU_ITEMS, sizeof(MAIN_MENU_ITEMS) / sizeof(MAIN_MENU_ITEMS[0] ), 0 } );
		ui.menuPointer = 0;

		// Init UI sprites
		InitSprite(ui.mainMenuSprite, game.mainMenueTexture, 0.38f, 0.35f);

		// Init MainMenu
		for (i = 0; i < MENU_POINTS_MAX_SIZE; i++)
		{
			InitShape(ui.checkboxesFraims[i], CHECKBOX_SIZE, CHECKBOX_SIZE, 1.0f, sf::Color::Green, SCREEN_WIDTH - 50.0f, SCREEN_HEIGHT * (0.20f + float(i) * 0.08f) + CHECKBOX_SIZE * 0.5f);
			InitShape(ui.checkboxes[i], CHECKBOX_SIZE, CHECKBOX_SIZE, 0.9f, sf::Color::Black, SCREEN_WIDTH - 49.0f, SCREEN_HEIGHT * (0.20f + float(i) * 0.08f) + CHECKBOX_SIZE * 0.5f / 0.9f);
			InitText(ui.menuPointsTexts[i], game.font, "Default title", sf::Color::White, menuIndentation, SCREEN_HEIGHT * (0.20f + float(i) * 0.08f));
		}

		// Init SubMenu
		for (i = 0; i < POP_MENU_POINTS_MAX_SIZE; i++)
		{
			InitText(ui.popMenuText[i], game.font, POP_MENU_WITH_CHOICE[i].first, sf::Color::White, SUB_MENU_INDENTATION, SCREEN_HEIGHT * (0.20f + float(i) * 0.06f));
		}

		//Init popUp background
		InitShape(ui.popUpBackground, 0.0f, 0.0f, 1.0f, sf::Color::Black, SCREEN_WIDTH * 0.5f , SCREEN_HEIGHT * 0.5f);

		// Init UI text
		InitText(ui.menuTitleText, game.font, SCORE_TITLE, sf::Color::Yellow, menuIndentation + 20.f, SCREEN_HEIGHT * 0.12f);
		InitText(ui.gameText, game.font, SCORE_TITLE, sf::Color::Yellow, SCREEN_WIDTH - 100.0f, 5.0f);
		InitText(ui.nameInputText, game.font, INPUT_TITLE, sf::Color::Yellow, SCREEN_WIDTH * 0.25f, SCREEN_HEIGHT * 0.25f);
	}
	//-----------------------------------------------------------------------------------------------------------
	void DrawMainMenu(Game& game, sf::RenderWindow& window)
	{
	const std::pair<std::string, UIEvents>* currentTitles = MAIN_MENU_ITEMS;
	int menuPointsCount = 0;
	int i = 0;

	float maxYPos = 0;
	float currentYPos = 0;

	window.clear();
	window.draw(game.ui.mainMenuSprite);
	// check menu state
		switch (game.ui.menuStack.top().state)
		{
			case MainMenu:
			{
				currentTitles = MAIN_MENU_ITEMS;
				menuPointsCount = sizeof(MAIN_MENU_ITEMS) / sizeof(MAIN_MENU_ITEMS[0] ); 
				break;
			}
			case DifficultyLevel:
			{
				currentTitles = DIFFICULTY_LEVEL_ITEMS;
				menuPointsCount = sizeof(DIFFICULTY_LEVEL_ITEMS) / sizeof(DIFFICULTY_LEVEL_ITEMS[0] );
				break;
			}
			case RecordsList:
			{
				currentTitles = DIFFICULTY_LEVEL_ITEMS;
				menuPointsCount = sizeof(DIFFICULTY_LEVEL_ITEMS) / sizeof(DIFFICULTY_LEVEL_ITEMS[0]);
				break;
			}
			case Settings:
			{
				currentTitles = SETTINGS_ITEMS;
				menuPointsCount = sizeof(SETTINGS_ITEMS) / sizeof(SETTINGS_ITEMS[0] );
				break;
			}
		}

		// Draw menu
		SetStringInText(game.ui.menuTitleText, MENU_TITLES.find(game.ui.menuStack.top().state)->second);
		window.draw(game.ui.menuTitleText);

		for (i = 0; i < menuPointsCount; i++)
		{
			SetStringInText(game.ui.menuPointsTexts[i], currentTitles[i].first);
			if (game.ui.drawPopUpMenu && i < sizeof(game.ui.popMenuText) / sizeof(game.ui.popMenuText[0] ) )
			{
				if (game.ui.menuPointer == i)
				{
					SetTextColor(game.ui.popMenuText[i], sf::Color::Green);
					SetTextColor(game.ui.menuPointsTexts[game.ui.menuStack.top().previewPointer], sf::Color::Green);
				}
				else
				{
					SetTextColor(game.ui.popMenuText[i], sf::Color::White);
				}
			}
			else
			{
				if (game.ui.menuPointer == i)
				{
					SetTextColor(game.ui.menuPointsTexts[i], sf::Color::Green);
				}
				else
				{
					SetTextColor(game.ui.menuPointsTexts[i], sf::Color::White);
				}
			}
			window.draw(game.ui.menuPointsTexts[i]);

			// draw check boxes
			if ((game.ui.menuStack.top().state == MenuStates::Settings || game.ui.menuStack.top().state == MenuStates::DifficultyLevel)
				&& currentTitles[i].second != GoBack ) 
			{

				switch (currentTitles[i].second)
				{
				case SetSound:
				{
					window.draw(game.ui.checkboxesFraims[i]);

					if (!(game.gameSettings & static_cast<uint32_t>(SettingsMode::SoundOn)))
					{
						window.draw(game.ui.checkboxes[i]);
					}
					break;
				}
				case SetMusic:
				{
					window.draw(game.ui.checkboxesFraims[i]);

					if (!(game.gameSettings & static_cast<uint32_t>(SettingsMode::MusicOn)))
					{
						window.draw(game.ui.checkboxes[i]);
					}
					break;
				}
				case SetEasyDifficulty:
				{
					window.draw(game.ui.checkboxesFraims[i]);

					if (game.difficulty == Easy)
					{
						window.draw(game.ui.checkboxes[i]);
					}
					break;
				}
				case SetNotEasyDifficulty:
				{
					window.draw(game.ui.checkboxesFraims[i]);

					if (game.difficulty == NotEasy)
					{
						window.draw(game.ui.checkboxes[i]);
					}
					break;
				}
				case SetMediumDifficulty:
				{
					window.draw(game.ui.checkboxesFraims[i]);

					if (game.difficulty == Medium)
					{
						window.draw(game.ui.checkboxes[i]);
					}
					break;
				}
				case SetNotMediumDifficulty:
				{
					window.draw(game.ui.checkboxesFraims[i]);

					if (game.difficulty == NotMedium)
					{
						window.draw(game.ui.checkboxes[i]);
					}
					break;
				}
				case SetHardDifficulty:
				{
					window.draw(game.ui.checkboxesFraims[i]);

					if (game.difficulty == Hard)
					{
						window.draw(game.ui.checkboxes[i]);
					}
					break;
				}
				}
			}
		}

		// Draw pop-up menu
		if (game.ui.drawPopUpMenu)
		{
			switch (game.ui.popMenuAction)
			{
			case CloseGame:
			{
				for (i = 0; i < sizeof(POP_MENU_WITH_CHOICE) / sizeof(POP_MENU_WITH_CHOICE[0] ); i++)
				{
					SetStringInText(game.ui.popMenuText[i], POP_MENU_WITH_CHOICE[i].first);
					game.ui.popMenuText[i].setPosition(SUB_MENU_INDENTATION, SCREEN_HEIGHT* (0.20f + float(i) * 0.06f) );
					window.draw(game.ui.popMenuText[i]);
				}
				break;
			}
			case OpenRecordList:
			{
				i = 0;
				for (const std::pair<int, ParticipantString> pair : game.ui.recordListText)
				{
					if (i < 10)
					{
						currentYPos = pair.second.listText.getPosition().y;

						if (currentYPos > maxYPos)
						{
							maxYPos = currentYPos;
						}
						window.draw(pair.second.listText);
					}
					i++;
				}
				SetStringInText(game.ui.popMenuText[0], POP_MENU_ONE_ITEM[0].first);
				game.ui.popMenuText[0].setPosition(SUB_MENU_INDENTATION, maxYPos + 40.0f );
				window.draw(game.ui.popMenuText[0]);
				break;
			}
			}
		}
		window.display();
	}
	//-----------------------------------------------------------------------------------------------------------
	void DrawPauseMenu(Game& game, sf::RenderWindow& window)
	{
		const std::pair<std::string, UIEvents>* currentTitles = POP_PAUSE_ITEMS;
		int menuPointsCount = sizeof(POP_PAUSE_ITEMS) / sizeof(POP_PAUSE_ITEMS[0]);;
		int i = 0;

		SetStringInText(game.ui.menuTitleText, MENU_TITLES.find(MenuStates::Pause)->second);
		window.draw(game.ui.menuTitleText);

		for (i = 0; i < menuPointsCount; i++)
		{
			SetStringInText(game.ui.menuPointsTexts[i], currentTitles[i].first);

			if (game.ui.menuPointer == i)
			{
				SetTextColor(game.ui.menuPointsTexts[i], sf::Color::Green);
			}
			else
			{
				SetTextColor(game.ui.menuPointsTexts[i], sf::Color::White);
			}
			window.draw(game.ui.menuPointsTexts[i]);
		}
		window.display();
	}

	//-----------------------------------------------------------------------------------------------------------
	void DrawGameOverMenu(Game& game, sf::RenderWindow& window)
	{
		const std::pair<std::string, UIEvents>* currentTitles = GAME_OVER_ITEMS;
		int menuPointsCount = sizeof(GAME_OVER_ITEMS) / sizeof(GAME_OVER_ITEMS[0]);
		int i = 0;

		window.clear();

		switch (game.ui.menuStack.top().state)
		{
		case MenuStates::SetName:
		{
			currentTitles = POP_MENU_WITH_CHOICE;
			menuPointsCount = sizeof(POP_MENU_WITH_CHOICE) / sizeof(POP_MENU_WITH_CHOICE[0]);
			break;
		}
		case MenuStates::GameOver:
		{
			currentTitles = GAME_OVER_ITEMS;
			menuPointsCount = sizeof(GAME_OVER_ITEMS) / sizeof(GAME_OVER_ITEMS[0]);
			break;
		}
		}

		SetStringInText(game.ui.menuTitleText, MENU_TITLES.find(game.ui.menuStack.top().state)->second);
		window.draw(game.ui.menuTitleText);

		for (i = 0; i < menuPointsCount; i++)
		{
			SetStringInText(game.ui.menuPointsTexts[i], currentTitles[i].first);

			if (game.ui.menuPointer == i)
			{
				SetTextColor(game.ui.menuPointsTexts[i], sf::Color::Green);
			}
			else
			{
				SetTextColor(game.ui.menuPointsTexts[i], sf::Color::White);
			}
			window.draw(game.ui.menuPointsTexts[i]);
		}

		//draw record list and input text
		if (game.ui.drawPopUpMenu)
		{
			window.draw(game.ui.nameInputText);
		}
		else
		{
			i = 0;
			for (const std::pair<int, ParticipantString> pair : game.ui.recordListText)
			{
				if (i < 5)
				{
					window.draw(pair.second.listText);
				}
				i++;
			}
		}
		window.display();
	}
	//-----------------------------------------------------------------------------------------------------------
	void DrawGameUI(Game& game, sf::RenderWindow& window)
	{
		game.ui.gameText.setString(SCORE_TITLE + std::to_string(game.score));
		window.draw(game.ui.gameText);
	}
	//-----------------------------------------------------------------------------------------------------------
	void SetStringInText(sf::Text& text, std::string string)
	{
		text.setString(string);
	}
	//-----------------------------------------------------------------------------------------------------------
	void SetShapeColor(sf::RectangleShape& button, const sf::Color& color)
	{
		button.setFillColor(color);
	}
	//-----------------------------------------------------------------------------------------------------------
	void SetTextColor(sf::Text& text, const sf::Color& color)
	{
		text.setFillColor(color);
	}
}

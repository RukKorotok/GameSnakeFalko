#include "InputHandlers.h"
#include "Math.h"
#include "Game.h"

namespace Snake
{
	//------------------------------------------------------------------------------------------------------------
	void HandleInputInGame(Game& game)
	{
		// Change player direction
		if (sf::Keyboard::isKeyPressed(RIGHT_DIRECTION) )
		{
			SetSnakeDirection(game, Direction::Right);
		}
		else if (sf::Keyboard::isKeyPressed(UP_DIRECTION) )
		{
			SetSnakeDirection(game, Direction::Up);
		}
		else if (sf::Keyboard::isKeyPressed(LEFT_DIRECTION) )
		{
			SetSnakeDirection(game, Direction::Left);
		}
		else if (sf::Keyboard::isKeyPressed(DOWN_DIRECTION) )
		{
			SetSnakeDirection(game, Direction::Down);
		}
		else if (sf::Keyboard::isKeyPressed(PAUSE))
		{
			game.ui.menuStack.push({ Pause, POP_PAUSE_ITEMS, sizeof(POP_PAUSE_ITEMS) / sizeof(POP_PAUSE_ITEMS[0]), 0 });
			game.ui.menuPointer = 0;
			game.state = State::Paused;
		}
	}
	//------------------------------------------------------------------------------------------------------------
	bool HandleInputOnGameEnded(Game& game, bool isAllKeysRealised, sf::Event event)
	{
		ParticipantString nameText;

		if (!isAllKeysRealised)
		{
			if (sf::Keyboard::isKeyPressed(DOWN_DIRECTION) && game.ui.menuPointer < (game.ui.menuStack.top().pointsCount - 1))
			{
				++game.ui.menuPointer;
				return true;
			}
			else if (sf::Keyboard::isKeyPressed(UP_DIRECTION) && game.ui.menuPointer > 0)
			{
				--game.ui.menuPointer;
				return true;
			}
			else if (sf::Keyboard::isKeyPressed(ENTER))
			{
				switch (game.ui.menuStack.top().menuItems[game.ui.menuPointer].second)
				{
				case InMainMenu:
				{
					game.ui.menuPointer = 0;
					game.ui.menuStack.pop();
					game.ui.inputString.clear();
					game.state = State::MainMenu;
					break;
				}
				case CloseGame:
				{
					game.state = State::ExitGame;
					break;
				}
				case AcceptSubMenu:
				{
					if (!game.ui.drawPopUpMenu)
					{
						game.ui.drawPopUpMenu = true;
						game.ui.menuPointer = 0;
					}
					else
					{
						game.ui.drawPopUpMenu = false;
						game.ui.menuPointer = 0;
						game.ui.menuStack.pop();
						game.ui.menuStack.push({ GameOver, GAME_OVER_ITEMS, sizeof(GAME_OVER_ITEMS) / sizeof(GAME_OVER_ITEMS[0]), 0 });
						nameText = game.ui.recordListText.find(0)->second;
						nameText.participant = game.ui.inputString;
						nameText.score = game.score;
						SetStringInText(nameText.listText, std::to_string(1) + "  " + nameText.participant + " --- " + std::to_string(nameText.score) );
						game.ui.recordListText[0] = nameText;
					}
					break;
				}
				case GoBack:
				{
					game.ui.drawPopUpMenu = false;
					game.ui.menuPointer = 0;
					game.ui.menuStack.pop();
					game.ui.menuStack.push({ GameOver, GAME_OVER_ITEMS, sizeof(GAME_OVER_ITEMS) / sizeof(GAME_OVER_ITEMS[0]), 0 });
					break;
				}
				}
				return true;;
			}

			else if (event.type == sf::Event::TextEntered && event.text.unicode < 128 && game.ui.drawPopUpMenu)
			{
				game.ui.inputString += static_cast<char>(event.text.unicode);
				game.ui.nameInputText.setString(INPUT_TITLE + game.ui.inputString);
				return true;
			}
		}
		return false;
	}
	//------------------------------------------------------------------------------------------------------------
	bool HandlerInputMenu(Game& game, bool isAllKeysRealised)
	{
		if (!isAllKeysRealised)
		{
			if (sf::Keyboard::isKeyPressed(DOWN_DIRECTION) && game.ui.menuPointer < (game.ui.menuStack.top().pointsCount - 1 ) )
			{
				++game.ui.menuPointer;
				return true;
			}
			else if (sf::Keyboard::isKeyPressed(UP_DIRECTION) && game.ui.menuPointer > 0)
			{
				--game.ui.menuPointer;
				return true;
			}
			else if (sf::Keyboard::isKeyPressed(GO_BACK) && game.ui.menuStack.size() > 1)
			{
				game.ui.menuPointer = game.ui.menuStack.top().previewPointer;
				game.ui.drawPopUpMenu = false;
				game.ui.menuStack.pop();
				return true;
			}
			else if (sf::Keyboard::isKeyPressed(ENTER))
			{
				switch (game.ui.menuStack.top().menuItems[game.ui.menuPointer].second)
				{
				case GameStart:
				{
					StartGame(game);
					StopSound(game.audio.intro);
					break;
				}
				case CloseGame:
				{
					game.ui.popMenuAction = game.ui.menuStack.top().menuItems[game.ui.menuPointer].second;
					game.ui.menuStack.push({ game.ui.menuStack.top().state, POP_MENU_WITH_CHOICE, sizeof(POP_MENU_WITH_CHOICE) / sizeof(POP_MENU_WITH_CHOICE[0] ),
						game.ui.menuPointer } );

					game.ui.menuPointer = 0;
					game.ui.drawPopUpMenu = true;
					break;
				}
				case GoToDifficultyLevel:
				{
					game.ui.menuStack.push({ DifficultyLevel, DIFFICULTY_LEVEL_ITEMS, sizeof(DIFFICULTY_LEVEL_ITEMS) / sizeof(DIFFICULTY_LEVEL_ITEMS[0]),
						game.ui.menuPointer } );

					game.ui.menuPointer = 0;
					break;
				}
				case OpenRecordList:
				{
					game.ui.popMenuAction = game.ui.menuStack.top().menuItems[game.ui.menuPointer].second;
					game.ui.menuStack.push({ game.ui.menuStack.top().state, POP_MENU_ONE_ITEM, sizeof(POP_MENU_ONE_ITEM) / sizeof(POP_MENU_ONE_ITEM[0]),
						game.ui.menuPointer });

					game.ui.menuPointer = 0;
					game.ui.drawPopUpMenu = true;
					break;
				}
				case GoToSettings:
				{
					game.ui.menuStack.push({ Settings,  SETTINGS_ITEMS, sizeof(SETTINGS_ITEMS) / sizeof(SETTINGS_ITEMS[0]), game.ui.menuPointer });
					game.ui.menuPointer = 0;
					break;
				}
				case SetSound:
				{
					ChangeGameSettings(game, SettingsMode::SoundOn);
					break;
				}
				case SetMusic:
				{
					ChangeGameSettings(game, SettingsMode::MusicOn);
					break;
				}
				case SetEasyDifficulty:
				{
					ChangeGameDifficulty(game, Easy);
					break;
				}
				case SetNotEasyDifficulty:
				{
					ChangeGameDifficulty(game, NotEasy);
					break;
				}
				case SetMediumDifficulty:
				{
					ChangeGameDifficulty(game, Medium);
					break;
				}
				case SetNotMediumDifficulty:
				{
					ChangeGameDifficulty(game, NotMedium);
					break;
				}
				case SetHardDifficulty:
				{
					ChangeGameDifficulty(game, Hard);
					break;
				}
				case AcceptSubMenu:
				{
					if (game.ui.drawPopUpMenu && game.ui.popMenuAction == CloseGame)
					{
						game.state = State::ExitGame;
						game.ui.menuPointer = game.ui.menuStack.top().previewPointer;
					}
				}
				case GoBack:
				{
					game.ui.menuPointer = game.ui.menuStack.top().previewPointer;
					game.ui.drawPopUpMenu = false;
					game.ui.menuStack.pop();

					break;
				}
				case ClosePopUpMenu:
				{
					game.ui.menuStack.push({ Settings,  SETTINGS_ITEMS, sizeof(SETTINGS_ITEMS) / sizeof(SETTINGS_ITEMS[0]), game.ui.menuPointer });
					game.ui.menuPointer = 0;
					game.ui.drawPopUpMenu = true;
					break;
				}
				}
				return true;
			}
		}
		return false;
	}
	//------------------------------------------------------------------------------------------------------------
	bool HandlerInputPause(Game& game, bool isAllKeysRealised)
	{
		if (!isAllKeysRealised)
		{
			if (sf::Keyboard::isKeyPressed(DOWN_DIRECTION) && game.ui.menuPointer < (game.ui.menuStack.top().pointsCount - 1))
			{
				++game.ui.menuPointer;
				return true;
			}
			else if (sf::Keyboard::isKeyPressed(UP_DIRECTION) && game.ui.menuPointer > 0)
			{
				--game.ui.menuPointer;
				return true;
			}
			else if (sf::Keyboard::isKeyPressed(ENTER))
			{
				switch (game.ui.menuStack.top().menuItems[game.ui.menuPointer].second)
				{
				case GoBack:
				{
					game.ui.menuPointer = 0;
					game.ui.menuStack.pop();
					game.state = State::InProgress;
					break;
				}
				case InMainMenu:
				{
					game.ui.menuPointer = 0;
					game.ui.menuStack.pop();
					game.state = State::MainMenu;
					break;
				}
				}
				return true;
			}
		}
		return false;
	}
}

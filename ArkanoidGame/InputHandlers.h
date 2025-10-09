#pragma once
#include "SFML/Graphics.hpp"

namespace Snake
{
	struct Game;

	void HandleInputInGame(Game& game);
	bool HandleInputOnGameEnded(Game& game, bool isAllKeysRealised, sf::Event event);
	bool HandlerInputMenu(Game& game, bool isAllKeysRealised);
	bool HandlerInputPause(Game& game, bool isAllKeysRealised);
}

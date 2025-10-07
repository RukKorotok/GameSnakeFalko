#pragma once
#include <SFML/Graphics.hpp>
#include "Config.h"
#include "Math.h"

namespace Snake
{
	struct Rock
	{
		int index = 0;
		sf::Sprite sprite;
		bool isInGame = false;
	};

	struct Game;

	void InitRock(Rock& rock, Game& game);
	void DrawRock(Rock& rock, sf::RenderWindow& window);
}


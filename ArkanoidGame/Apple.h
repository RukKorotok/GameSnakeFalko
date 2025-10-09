#pragma once
#include <SFML/Graphics.hpp>
#include "Grid.h"
#include "Config.h"
#include "Math.h"

namespace Snake
{

	struct Apple
	{
		int index = 0;
		sf::Sprite sprite;
		sf::Color color = sf::Color::White;
		IndexEvents type = IndexEvents::Eat;
		bool isInGame = false;
	};

	struct Game;

	void InitApple(Apple& apple, Game& game, IndexEvents appleType);
	void RemoveApple(Apple& apple, Game& game);
	void DrawApple(Apple& apple, sf::RenderWindow& window, Game& game);
}

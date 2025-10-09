#include "Apple.h"
#include "Game.h"

namespace Snake
{
	//-----------------------------------------------------------------------------------------------------------
	void InitApple(Apple& apple, Game& game, IndexEvents appleType)
	{
		//generate index
		int currentIndex = GetRandomIndex(game.grid.maxIndex);

		while(!CheckIndexForFree(game, currentIndex))
		{
			currentIndex = GetRandomIndex(game.grid.maxIndex);
		}

		//add index to map
		AddIndexToEventMap(game, currentIndex, appleType);
		apple.index = currentIndex;
		apple.type = appleType;

		//set visual
		apple.sprite.setTexture(game.appleTexture);
		SetSpriteSize(apple.sprite, CELL_SIZE, CELL_SIZE);
		SetSpriteRelativeOrigin(apple.sprite, 0.5f, 0.5f);
		apple.sprite.setPosition(GetPositionFromIndex(game, currentIndex).x, GetPositionFromIndex(game, currentIndex).y);
		switch (appleType)
		{
		case Eat:
		{
			apple.sprite.setColor(sf::Color::White);
			break;
		}
		case ScoreUp:
		{
			apple.sprite.setColor(sf::Color::Magenta);
			break;
		}
		case Poison:
		{
			apple.sprite.setColor(sf::Color::Green);
			break;
		}
		case Disorient:
		{
			apple.sprite.setColor(sf::Color::Blue);
			break;
		}
		}
	}
	//-----------------------------------------------------------------------------------------------------------
	void RemoveApple(Apple& apple, Game& game)
	{
		apple.sprite.setScale(0.0f, 0.0f);
		RemoveIndexToEventMap(game, apple.index);
	}
	//-----------------------------------------------------------------------------------------------------------
	void DrawApple(Apple& apple, sf::RenderWindow& window, Game& game)
	{
		window.draw(apple.sprite);
	}
}

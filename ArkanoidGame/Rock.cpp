#include "Rock.h"
#include "Game.h"

namespace Snake
{

	//-----------------------------------------------------------------------------------------------------------
	void InitRock(Rock& rock, Game& game)
	{
		// get index
		int currentIndex = 0;
		currentIndex = GetRandomIndex(game.grid.maxIndex);
		while (!CheckIndexForFree(game, currentIndex))
		{
			currentIndex = GetRandomIndex(game.grid.maxIndex);
		}

		//set to map
		AddIndexToEventMap(game, currentIndex, IndexEvents::Wall);
		rock.index = currentIndex;

		rock.sprite.setTexture(game.rockTexture);
		SetSpriteSize(rock.sprite, CELL_SIZE, CELL_SIZE);
		SetSpriteRelativeOrigin(rock.sprite, 0.5f, 0.5f);
		rock.sprite.setPosition(GetPositionFromIndex(game, currentIndex).x, GetPositionFromIndex(game, currentIndex).y);
	}
	//-----------------------------------------------------------------------------------------------------------
	void DrawRock(Rock& rock, sf::RenderWindow& window)
	{
		window.draw(rock.sprite);
	}
}

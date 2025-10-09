#include "Game.h"
#include "Grid.h"

namespace Snake
{
	void InitGrid(Game& game)
	{
		game.grid.maxIndex = int(SCREEN_WIDTH / CELL_SIZE) + int(SCREEN_HEIGHT / CELL_SIZE) * 1000;
		int xCount = GetXCoordFromIndex(game.grid.maxIndex);
		int yCount = GetYCoordFromIndex(game.grid.maxIndex);

		for (int x = 0; x < xCount; x++)
		{
			for (int y = 0; y < yCount; y++)
			{
				game.grid.indexLocationMap[y * Y_MULTY + x] = { float(x) * CELL_SIZE + CELL_SIZE* 0.5f, float(y) * CELL_SIZE + CELL_SIZE * 0.5f };
			}
		}
	}
	//-----------------------------------------------------------------------------------------------------------
	Position2D GetPositionFromIndex(Game& game, int index)
	{
		return game.grid.indexLocationMap.find(index)->second;
	}
	//-----------------------------------------------------------------------------------------------------------
	bool AddIndexToEventMap(Game& game, int index, IndexEvents event)
	{
		if (!game.grid.indexEventMap.count(index) )
		{
			game.grid.indexEventMap[index] = event;
			return true;
		}
		return false;
	}
	//-----------------------------------------------------------------------------------------------------------
	bool RemoveIndexToEventMap(Game& game, int index)
	{
		if (game.grid.indexEventMap.count(index) )
		{
			game.grid.indexEventMap.erase(index);
			return true;
		}
		return false;
	}
	//-----------------------------------------------------------------------------------------------------------
	void CleareEventMap(Game& game)
	{
		game.grid.indexEventMap.clear();
	}
	//-----------------------------------------------------------------------------------------------------------
	IndexEvents GetEventMapValue(Game& game, int index)
	{
		return game.grid.indexEventMap.find(index)->second;
	}
	//-----------------------------------------------------------------------------------------------------------
	bool CheckIndexForValid(Game& game, int index)
	{
		return game.grid.indexLocationMap.count(index);
	}
	//-----------------------------------------------------------------------------------------------------------
	bool CheckIndexForFree(Game& game, int index)
	{
		return !game.grid.indexEventMap.count(index);
	}
	//-----------------------------------------------------------------------------------------------------------
	int GetXCoordFromIndex(int index)
	{
		return index - index / Y_MULTY * Y_MULTY;
	}
	//-----------------------------------------------------------------------------------------------------------
	int GetYCoordFromIndex(int index)
	{
		return index / Y_MULTY;
	}
	//-----------------------------------------------------------------------------------------------------------
	int GetNewIndexForDirection(Direction direction, int index, bool forwardMove)
	{
		switch (direction)
		{
		case Direction::Right:
		{
			if (forwardMove)
			{
				return index + 1;
			}
			else
			{
				return index - 2;
			}
		}
		case Direction::Up:
		{
			if (forwardMove)
			{
				return index - 1000;
			}
			else
			{
				return index + 2000;
			}
		}
		case Direction::Left:
		{
			if (forwardMove)
			{
				return index - 1;
			}
			else
			{
				return index + 2;
			}
		}
		case Direction::Down:
		{
			if (forwardMove)
			{
				return index + 1000;
			}
			else
			{
				return index - 2000;
			}
		}
		default:
		{
			return -1;
		}
		}
	}
	//-----------------------------------------------------------------------------------------------------------
	int GetRandomIndex(int maxIndex)
	{
		int indexX;
		int indexY;
		indexX = rand() % GetXCoordFromIndex(maxIndex);
		indexY = rand() % GetYCoordFromIndex(maxIndex);
		
		return indexY * Y_MULTY + indexX;

	}

}

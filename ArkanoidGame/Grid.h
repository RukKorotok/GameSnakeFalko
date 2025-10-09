#pragma once
#include <SFML/Graphics.hpp>
#include "Config.h"
#include "Math.h"

namespace Snake
{
	enum IndexEvents
	{
		Eat = 0,
		ScoreUp,
		Poison,
		Disorient,
		Body,
		Wall
	};

	struct Grid
	{
		std::map<int, Position2D> indexLocationMap;
		std::map<int, IndexEvents> indexEventMap;
		int maxIndex = 0;
	};

	const int Y_MULTY = 1000;

	struct Game;
	
	void InitGrid(Game& game);
	Position2D GetPositionFromIndex(Game& game, int index);
	bool AddIndexToEventMap(Game& game, int index, IndexEvents event);
	bool RemoveIndexToEventMap(Game& game, int index);
	void CleareEventMap(Game& game);
	IndexEvents GetEventMapValue(Game& game, int index);
	bool CheckIndexForValid(Game& game, int index);
	bool CheckIndexForFree(Game& game, int index);
	int GetXCoordFromIndex(int index);
	int GetYCoordFromIndex(int index);
	int GetNewIndexForDirection(Direction direction, int index, bool forwardMove);
	int GetRandomIndex(int maxIndex);
}

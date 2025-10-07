#pragma once
#include <SFML/Graphics.hpp>
#include "Config.h"
#include "Math.h"

namespace Snake
{
	struct SnakeSegment
	{
		int index = 0;
		Position2D position;
		Direction direction = Direction::Right;
		sf::Sprite sprite;
	};
	struct Snake
	{
		std::vector<SnakeSegment> segments;
		float speed = 0.0f;
		Direction newDirection = Direction::Right;
		bool needAddSegment = false;
		float currentStepTime = 0.0f;
		bool isNormalOrientation = true;
		int toEndDobleSpeedSteps = 0;
		int toEndDisorientationSteps = 0;

		void setToDefault() {
			segments.clear();
			speed = 0.0f;
			newDirection = Direction::Right;
			needAddSegment = false;
			currentStepTime = 0.0f;
			isNormalOrientation = true;
			toEndDobleSpeedSteps = 0;
			toEndDisorientationSteps = 0;
		}
	};

	struct Game;

	void InitSnake(Snake& player, Game& game);
	void DrawSnake(Snake& plater, sf::RenderWindow& window);
	void SetSnakeDirection(Game& game, Direction direction);
	void RefreshSnake(Game& game, float deltaTime);
	void RotateSegment(SnakeSegment& segment, Direction direction);
	void RotateSegmentForTurn(SnakeSegment& segment, Direction forwardDirection, Direction backwardDirection);
	void AddSegment(Snake& player, Game& game);
	void MoveSnakeOnStep(Snake& player, Game& game);
	bool CheckCalculateMoveStep(Snake& player, float deltaTime);
	void RemoveSnake(Game& game);
	void ChangeSnakeColor(Game& game, sf::Color color);
}

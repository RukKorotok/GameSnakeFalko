#include "Player.h"
#include "Game.h"

namespace Snake
{
	//-----------------------------------------------------------------------------------------------------------
	void InitSnake(Snake& player, Game& game)
	{
		player.setToDefault();

		SnakeSegment currentSegment;
		sf::Vector2f location;
		for (int i = 0; i < SNAKE_START_SIZE; i++)
		{
			// Init player state
			currentSegment.index = GetXCoordFromIndex(game.grid.maxIndex) / 2 - i  + GetYCoordFromIndex(game.grid.maxIndex) / 2 * 1000;
			currentSegment.position = game.grid.indexLocationMap.find(currentSegment.index)->second;
			currentSegment.direction = Direction::Right;

			// Init player sprites
			switch (i)
			{
			case 0:
			{
				currentSegment.sprite.setTexture(game.headTexture);
				break;
			}
			case SNAKE_START_SIZE - 1:
			{
				AddIndexToEventMap(game, currentSegment.index, IndexEvents::Body);
				currentSegment.sprite.setTexture(game.tailTexture);
				break;
			}
			default:
			{
				AddIndexToEventMap(game, currentSegment.index, IndexEvents::Body);
				currentSegment.sprite.setTexture(game.bodyLineTexture);
				break;
			}
			}
			SetSpriteSize(currentSegment.sprite, CELL_SIZE, CELL_SIZE);
			SetSpriteRelativeOrigin(currentSegment.sprite, 0.5f, 0.5f);
			currentSegment.sprite.setRotation(0.0f);

			player.segments.push_back(currentSegment);
		}
		player.speed = INITIAL_STEP_TIME * int(game.difficulty);

		ChangeSnakeColor(game, sf::Color::Yellow);
	}
	//-----------------------------------------------------------------------------------------------------------
	void DrawSnake(Snake& player, sf::RenderWindow& window)
	{
		for (int i = 0; i < player.segments.size(); i++)
		{
			player.segments[i].sprite.setPosition(player.segments[i].position.x, player.segments[i].position.y);
			window.draw(player.segments[i].sprite);
		}
	}
	// ----------------------------------------------------------------------------------------------------------
	void SetSnakeDirection(Game& game, Direction direction)
	{
		switch (direction)
		{
		case Direction::Right:
		{
			if (game.player.segments[0].direction != Direction::Left)
			{
				if (game.player.toEndDisorientationSteps > 0 && game.player.segments[0].direction != Direction::Left)
				{
					game.player.newDirection = Direction::Left;
				}
				else
				{
					game.player.newDirection = direction;
				}
			}
			break;
		}
		case Direction::Up:
		{
			if (game.player.segments[0].direction != Direction::Down)
			{
				if (game.player.toEndDisorientationSteps > 0 && game.player.segments[0].direction != Direction::Down)
				{
					game.player.newDirection = Direction::Down;
				}
				else
				{
					game.player.newDirection = direction;
				}
			}
			break;
		}
		case Direction::Left:
		{
			if (game.player.segments[0].direction != Direction::Right)
			{
				if (game.player.toEndDisorientationSteps > 0 && game.player.segments[0].direction != Direction::Right)
				{
					game.player.newDirection = Direction::Right;
				}
				else
				{
					game.player.newDirection = direction;
				}
			}
			break;
		}
		case Direction::Down:
		{
			if (game.player.segments[0].direction != Direction::Up)
			{
				if (game.player.toEndDisorientationSteps > 0 && game.player.segments[0].direction != Direction::Up)
				{
					game.player.newDirection = Direction::Up;
				}
				else
				{
					game.player.newDirection = direction;
				}
			}
			break;
		}
		}
	}
	//-----------------------------------------------------------------------------------------------------------
	void RefreshSnake(Game& game, float deltaTime)
	{
		if (game.startTime < START_DELAY)
		{
			game.startTime += deltaTime;
		}
		else
		{
			if (game.player.currentStepTime < INITIAL_STEP_TIME / float(game.difficulty))
			{
				if (game.player.toEndDobleSpeedSteps > 0)
				{
					game.player.currentStepTime += deltaTime * 2.0f;
				}
				else
				{
					game.player.currentStepTime += deltaTime;
				}
			}
			else
			{
				game.player.currentStepTime = 0.0f;
				MoveSnakeOnStep(game.player, game);

				if (game.player.toEndDobleSpeedSteps > 0)
				{
					game.player.toEndDobleSpeedSteps--;
					ChangeSnakeColor(game, sf::Color::Green);
				}
				else
				{
					game.player.toEndDobleSpeedSteps = 0;
				}

				if (game.player.toEndDisorientationSteps > 0)
				{
					game.player.toEndDisorientationSteps--;
					ChangeSnakeColor(game, sf::Color::Blue);
				}
				else
				{
					game.player.toEndDisorientationSteps = 0;
				}
				if (game.player.toEndDobleSpeedSteps == 0 && game.player.toEndDisorientationSteps == 0)
				{
					ChangeSnakeColor(game, sf::Color::White);
				}
			}
		}
	}
	//-----------------------------------------------------------------------------------------------------------
	void RotateSegment(SnakeSegment& segment, Direction direction)
	{
		switch (direction)
		{
		case Direction::Right:
		{
			segment.sprite.setRotation(0.0f);

			break;
		}
		case Direction::Up:
		{
			segment.sprite.setRotation(-90.0f);

			break;
		}
		case Direction::Left:
		{
			segment.sprite.setRotation(180.0f);

			break;
		}
		case Direction::Down:
		{
			segment.sprite.setRotation(90.0f);

			break;
		}
		}
	}
	//-----------------------------------------------------------------------------------------------------------
	void RotateSegmentForTurn(SnakeSegment& segment, Direction forwardDirection, Direction backwardDirection)
	{
		switch (forwardDirection)
		{
		case Direction::Right:
		{
			switch (backwardDirection)
			{
			case Direction::Up:
			{
				segment.sprite.setRotation(0.0f);
				break;
			}
			case Direction::Left:
			{
				segment.sprite.setRotation(0.0f);
				break;
			}
			case Direction::Down:
			{
				segment.sprite.setRotation(-90.0f);
				break;
			}
			}
			break;
		}
		case Direction::Up:
		{
			switch (backwardDirection)
			{
			case Direction::Left:
			{
				segment.sprite.setRotation(-90.0f);
				break;
			}
			case Direction::Down:
			{
				segment.sprite.setRotation(-90.0f);
				break;
			}
			case Direction::Right:
			{
				segment.sprite.setRotation(180.0f);
				break;
			}
			}
			break;
		}
		case Direction::Left:
		{
			switch (backwardDirection)
			{
			case Direction::Down:
			{
				segment.sprite.setRotation(180.0f);
				break;
			}
			case Direction::Right:
			{
				segment.sprite.setRotation(00.0f);
				break;
			}
			case Direction::Up:
			{
				segment.sprite.setRotation(90.0f);
				break;
			}
			}
			break;
		}
		case Direction::Down:
		{
			switch (backwardDirection)
			{
			case Direction::Right:
			{
				segment.sprite.setRotation(90.0f);
				break;
			}
			case Direction::Up:
			{
				segment.sprite.setRotation(0.0f);
				break;
			}
			case Direction::Left:
			{
				segment.sprite.setRotation(00.0f);
				break;
			}
			}
			break;
		}
		}
	}
	//-----------------------------------------------------------------------------------------------------------
	void AddSegment(Snake& player, Game& game)
	{
		SnakeSegment currentSegment;

		currentSegment.sprite.setTexture(game.tailTexture);

		SetSpriteSize(currentSegment.sprite, CELL_SIZE, CELL_SIZE);
		SetSpriteRelativeOrigin(currentSegment.sprite, 0.5f, 0.5f);
		currentSegment.sprite.setRotation(0.0f);

		player.segments.push_back(currentSegment);
	}
	//-----------------------------------------------------------------------------------------------------------
	void MoveSnakeOnStep(Snake& player, Game& game)
	{
		int newIndex = 0;

		//Update head direction
		player.segments[0].direction = player.newDirection;

		for (int i = int(game.player.segments.size() ) - 1; i > 0; i--)
		{
			if (i <= int(game.player.segments.size() ) - 2)
			{
				AddIndexToEventMap(game, player.segments[i].index, IndexEvents::Body);

				//Bend handle
				if (player.segments[i - 1].direction != player.segments[i].direction)
				{
					player.segments[i].sprite.setTexture(game.bodyTurnTexture);
					RotateSegmentForTurn(player.segments[i], player.segments[i - 1].direction, player.segments[i].direction);
				}
				else
				{
					player.segments[i].sprite.setTexture(game.bodyLineTexture);
					RotateSegment(player.segments[i], player.segments[i - 1].direction);
				}
			}
			else
			{
				//Remove index and rotate tile
				RemoveIndexToEventMap(game, player.segments[i].index);
				RotateSegment(player.segments[i], player.segments[i - 1].direction);
			}
			player.segments[i].position = game.grid.indexLocationMap.find(player.segments[i - 1].index)->second;
			player.segments[i].index = player.segments[i - 1].index;
			player.segments[i].direction = player.segments[i - 1].direction;
	
			//Add segment
			if (player.needAddSegment == true)
			{
				AddSegment(game.player, game);
				game.player.needAddSegment = false;
			}	
		}
		//Get new index for head 
		newIndex = GetNewIndexForDirection(player.newDirection, player.segments[0].index, true);
		if (CheckIndexForValid(game, newIndex))
		{
			player.segments[0].index = GetNewIndexForDirection(player.newDirection, player.segments[0].index, true);
			player.segments[0].position = game.grid.indexLocationMap.find(game.player.segments[0].index)->second;
			RotateSegment(player.segments[0], player.segments[0].direction);
		}
		else
		{
			SetGameOver(game);
		}
	}
	//-----------------------------------------------------------------------------------------------------------
	bool CheckCalculateMoveStep(Snake& player, float deltaTime)
	{
		if (player.currentStepTime < INITIAL_STEP_TIME)
		{
			player.currentStepTime += deltaTime;
			return false;
		}
		else
		{
			player.currentStepTime = 0.0f;
			return true;
		}
	}
	//-----------------------------------------------------------------------------------------------------------
	void RemoveSnake(Game& game)
	{
		game.player.segments.clear();
	}
	//-----------------------------------------------------------------------------------------------------------
	void ChangeSnakeColor(Game& game, sf::Color color)
	{
		if (game.player.segments[0].sprite.getColor() != color)
		{
			for (int i = 0; i < game.player.segments.size(); i++)
			{
				game.player.segments[i].sprite.setColor(color);
			}
		}
	}
}

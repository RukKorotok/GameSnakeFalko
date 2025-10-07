#include "Math.h"
#include <cstdlib>
#include <SFML/Graphics.hpp>

namespace Snake
{
	//------------------------------------------------------------------------------------------------------------
	void SetSpriteSize(sf::Sprite& sprite, float desiredWidth, float desiredHeight)
	{
		sf::FloatRect spriteRect = sprite.getLocalBounds();
		sf::Vector2f scale = {desiredWidth / spriteRect.width, desiredHeight / spriteRect.height};
		sprite.setScale(scale);
	}
	//------------------------------------------------------------------------------------------------------------
	void SetSpriteRelativeOrigin(sf::Sprite& sprite, float originX, float originY)
	{
		sf::FloatRect spriteRect = sprite.getLocalBounds();
		sprite.setOrigin(originX * spriteRect.width, originY * spriteRect.height);
	}
}

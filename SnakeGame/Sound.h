#pragma once
#include "SFML/Audio.hpp"

namespace Snake
{
	enum SoundType
	{
		Music = 0,
		Sound
	};
	struct Audio
	{
		std::pair<sf::Sound, SoundType> eat;
		std::pair<sf::Sound, SoundType> death;
		std::pair<sf::Sound, SoundType> intro;
		std::pair<sf::Sound, SoundType> pause;
	};

	struct Game;

	void InitSound(Audio& sound, const Game& game);
	void PlaySound(const Game& game, std::pair<sf::Sound, SoundType>& sound);
	void StopSound(std::pair<sf::Sound, SoundType>& sound);
}

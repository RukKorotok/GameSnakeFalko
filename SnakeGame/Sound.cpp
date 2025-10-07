#include "Sound.h"
#include "Game.h"

namespace Snake
{

	//------------------------------------------------------------------------------------------------------------
	void InitSound(Audio& sound, const Game& game)
	{
		sound.eat.first.setBuffer(game.eatAppleWave);
		sound.eat.second = Sound;
		sound.pause.first.setBuffer(game.pauseWave);
		sound.pause.second = Sound;
		sound.death.first.setBuffer(game.deathWave);
		sound.death.second = Sound;
		sound.intro.first.setBuffer(game.introWave);
		sound.intro.second = Music;
	}
	//------------------------------------------------------------------------------------------------------------
	void PlaySound(const Game& game, std::pair<sf::Sound, SoundType>& sound)
	{
		switch (sound.second)
		{
		case Sound:
		{
			if (game.gameSettings & static_cast<uint32_t>(SettingsMode::SoundOn))
			{
				sound.first.play();
			}
		}
		case Music:
		{
			if (game.gameSettings & static_cast<uint32_t>(SettingsMode::MusicOn))
			{
				sound.first.play();
			}
		}
		}
	}
	//-----------------------------------------------------------------------------------------------------------
	void StopSound(std::pair<sf::Sound, SoundType>& sound)
	{
		sound.first.stop();
	}
}

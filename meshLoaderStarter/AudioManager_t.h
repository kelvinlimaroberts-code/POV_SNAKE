#pragma once
#define _USE_MATH_DEFINES
// I was asked to look at this website for a blog https://gameprogrammingpatterns.com/singleton.html
// for audio https://github.com/microsoft/DirectXTK/wiki/Creating-and-playing-sounds
#include <Audio.h>		//for audio


enum SFX {CRUNCH, WIN, LOSE};


class AudioManager_t 
{
public:
	//standard stuff
	~AudioManager_t() { Release(); }
	AudioManager_t(const AudioManager_t&) = delete;
	AudioManager_t& operator=(const AudioManager_t&) = delete;

	static AudioManager_t& Instance()
	{
		static AudioManager_t instance;
		return instance;
	}

	void PlayMusic(bool shouldPlay = true);
	void PlaySFX(SFX sound);
private:
	//singleton
	//static AudioManager_t* instance;
	void Initialise();
	void Release();
	AudioManager_t() { Initialise(); }
	
	//sounds
	std::unique_ptr<DirectX::AudioEngine> m_audEngine;
	std::unique_ptr<DirectX::SoundEffect> m_backingTrack;
	std::unique_ptr<DirectX::SoundEffectInstance> m_backingLoop;
	std::unique_ptr<DirectX::SoundEffect> m_crunch;
	std::unique_ptr<DirectX::SoundEffect> m_win;
	std::unique_ptr<DirectX::SoundEffect> m_lose;
};


#pragma once
#define _USE_MATH_DEFINES

#include <math.h>		//for pi
#include <cmath>		//for pi
#include <Audio.h>		//for audio
#include "Singleton.h"

enum SFX {CRUNCH, WIN, LOSE};


class AudioManager_t : public Singleton<AudioManager_t>
{
public:
	//standard stuff
	AudioManager_t() {}
	~AudioManager_t() {
		Release();
	}
	void Initialise();
	void Release();

	void PlayMusic(bool shouldPlay = true);
	void PlaySFX(SFX sound);

private:
	//sounds
	std::unique_ptr<DirectX::AudioEngine> m_audEngine;
	std::unique_ptr<DirectX::SoundEffect> m_backingTrack;
	std::unique_ptr<DirectX::SoundEffectInstance> m_backingLoop;
	std::unique_ptr<DirectX::SoundEffect> m_crunch;
	std::unique_ptr<DirectX::SoundEffect> m_win;
	std::unique_ptr<DirectX::SoundEffect> m_lose;
};



#include "AudioManager_t.h"

#include <math.h>		//for pi
#include <cmath>		//for pi

AudioManager_t::~AudioManager_t()
{
	Release();
	delete &Instance();
	//&Instance() = nullptr;
}



void AudioManager_t::Initialise()
{
	//load sounds manager
	DirectX::AUDIO_ENGINE_FLAGS eflags = DirectX::AudioEngine_Default;
#ifdef _DEBUG
	eflags |= DirectX::AudioEngine_Debug;
#endif
	m_audEngine = std::make_unique<DirectX::AudioEngine>(eflags);

	//load music
	m_backingTrack = std::make_unique<DirectX::SoundEffect>(m_audEngine.get(), L"data/Sounds/goofy ahh beat.wav");
	m_backingLoop = m_backingTrack->CreateInstance();
	m_crunch = std::make_unique<DirectX::SoundEffect>(m_audEngine.get(), L"data/Sounds/CRUNCH.wav");
	m_win = std::make_unique<DirectX::SoundEffect>(m_audEngine.get(), L"data/Sounds/win.wav");
	m_lose = std::make_unique<DirectX::SoundEffect>(m_audEngine.get(), L"data/Sounds/death.wav");
}

void AudioManager_t::Release()
{
	//tidy audio
	if (m_audEngine)
	{
		m_audEngine->Suspend();
	}
	m_backingLoop.reset();
	m_backingTrack.reset();
	m_crunch.reset();
	m_win.reset();
	m_lose.reset();
}




void AudioManager_t::PlayMusic(bool shouldPlay)
{
	if (shouldPlay)
	{
		m_backingLoop->Play(true);
	}
	else
	{
		m_backingLoop->Pause();
	}
}




void AudioManager_t::PlaySFX(SFX sound)
{
	switch (sound)
	{
	case CRUNCH:
		m_crunch->Play();
		break;
	case WIN:
		m_win->Play();
		break;
	case LOSE:
		m_lose->Play();
		break;
	}
}
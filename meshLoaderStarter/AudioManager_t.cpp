#include "AudioManager_t.h"


void AudioManager_t::Initialise()
{
	//load sounds manager
	AUDIO_ENGINE_FLAGS eflags = AudioEngine_Default;
#ifdef _DEBUG
	eflags |= AudioEngine_Debug;
#endif
	m_audEngine = std::make_unique<AudioEngine>(eflags);

	//load music
	m_backingTrack = std::make_unique<SoundEffect>(m_audEngine.get(), L"data/Sounds/goofy ahh beat.wav");
	m_backingLoop = m_backingTrack->CreateInstance();
	m_crunch = std::make_unique<SoundEffect>(m_audEngine.get(), L"data/Sounds/CRUNCH.wav");
	m_win = std::make_unique<SoundEffect>(m_audEngine.get(), L"data/Sounds/win.wav");
	m_lose = std::make_unique<SoundEffect>(m_audEngine.get(), L"data/Sounds/death.wav");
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




void AudioManager_t::PlayMusic(bool shouldPlay = true);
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
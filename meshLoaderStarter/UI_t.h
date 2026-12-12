#pragma once
#include "D3DUtil.h"
#include "SpriteFont.h"
#include "Sprite.h"



enum AvailableFont {COMIC_SANS, ALGERIAN};

class UI_t
{
public:
	//make singleton using lukes method
	UI_t(const UI_t&) = delete;
	UI_t& operator=(const UI_t&) = delete;
	static UI_t& Instance()
	{
		static UI_t instance;
		return instance;
	}
	void BeginRender();
	void EndRender();
	void Write(AvailableFont font = COMIC_SANS, const char* msg = "hi", DirectX::SimpleMath::Vector2 pos = {0,0}, DirectX::XMVECTOR colour = Colours::White);
	void WriteStartMessage();
	void WriteGameOverMessage();
	void WriteScore(int score);
	void SetEndMsgAsWinMsg(bool didWin);
private:
	UI_t();
	~UI_t();
	DirectX::SimpleMath::Vector2 GetScreenSize();
	//reference to my d3d
	MyD3D& d3d;
	//saved fonts for printing 
	DirectX::SpriteFont* mpComicSans = nullptr, * mpAlgerian = nullptr;
	DirectX::SpriteBatch* mpSpriteBatch = nullptr;
	//saved sprites
	Sprite appleImage;

	//saved messages
	const char* startMsg = "WASD to Start";
	const char* gameOverMsg = "Game Over";
	const char* winMsg = "Somehow you beat this game. Congratualtions";
	bool showWinMsg = false;
};


#pragma once
#include "D3DUtil.h"
#include "SpriteFont.h"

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
	void Write(AvailableFont font = COMIC_SANS, char* msg = "hi", DirectX::SimpleMath::Vector2 pos = {0,0}, DirectX::XMVECTOR colour = Colours::White);
	void BeginRender();
	void EndRender();
private:
	UI_t();
	~UI_t();
	//saved fonts for printing 
	DirectX::SpriteFont* mpComicSans = nullptr, * mpAlgerian = nullptr;
	DirectX::SpriteBatch* mpSpriteBatch = nullptr;
};


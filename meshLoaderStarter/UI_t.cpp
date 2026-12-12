#include "UI_t.h"
#include "WindowUtils.h"
#include "D3D.h"


void UI_t::BeginRender()
{
	mpSpriteBatch->Begin();
}

void UI_t::EndRender()
{
	mpSpriteBatch->End();
}

void UI_t::Write(AvailableFont font, const char* msg, DirectX::SimpleMath::Vector2 pos, DirectX::XMVECTOR colour)
{
	DirectX::SpriteFont* inUseFont;
	switch (font)
	{
	case COMIC_SANS:
		inUseFont = mpComicSans;
		break;
	case ALGERIAN:
		inUseFont = mpAlgerian;
		break;
	default:
		inUseFont = mpComicSans;
		break;
	}

	RECT dim = inUseFont->MeasureDrawBounds(msg, DirectX::SimpleMath::Vector2(0,0));
	inUseFont->DrawString(mpSpriteBatch, msg, pos, colour);
}

void UI_t::WriteStartMessage()
{
	RECT dim = mpComicSans->MeasureDrawBounds(startMsg, DirectX::SimpleMath::Vector2(0, 0));
	DirectX::SimpleMath::Vector2 pos = { (GetScreenSize().x - dim.right)/ 2, GetScreenSize().y - dim.bottom*4};
	mpComicSans->DrawString(mpSpriteBatch, startMsg, pos);
}

void UI_t::WriteGameOverMessage()
{
	if (showWinMsg)
	{
		RECT dim = mpAlgerian->MeasureDrawBounds(winMsg, DirectX::SimpleMath::Vector2(0, 0));
		DirectX::SimpleMath::Vector2 pos = { (GetScreenSize().x - dim.right) / 2, dim.bottom * 2.f };
		mpAlgerian->DrawString(mpSpriteBatch, winMsg, pos);
	}
	else
	{
		RECT dim = mpAlgerian->MeasureDrawBounds(gameOverMsg, DirectX::SimpleMath::Vector2(0, 0));
		DirectX::SimpleMath::Vector2 pos = { (GetScreenSize().x - dim.right) / 2, dim.bottom * 2.f };
		mpAlgerian->DrawString(mpSpriteBatch, gameOverMsg, pos);
	}
}

void UI_t::WriteScore(int score)
{
	appleImage.Draw(*mpSpriteBatch);
	DirectX::SimpleMath::Vector2 pos = { appleImage.GetScreenSize().x , appleImage.GetScreenSize().y / 2};
	Write(COMIC_SANS, std::to_string(score).c_str(), pos);
}

void UI_t::SetEndMsgAsWinMsg(bool didWin)
{
	showWinMsg = didWin;
}

UI_t::UI_t() : d3d(WinUtil::Get().GetD3D()), appleImage(d3d)
{
	//set up sprite batch
	mpSpriteBatch = new DirectX::SpriteBatch(&d3d.GetDeviceCtx());
	assert(mpSpriteBatch);
	//set up fonts and text
	mpComicSans = new DirectX::SpriteFont(&d3d.GetDevice(), L"../bin/data/comicSansMS.spritefont");
	assert(mpComicSans);
	mpAlgerian = new DirectX::SpriteFont(&d3d.GetDevice(), L"../bin/data/algerian.spritefont");
	assert(mpAlgerian);
	//set up apple sprite
	appleImage.SetTex(*d3d.GetCache().LoadTexture(&d3d.GetDevice(), "../bin/data/snakeStuff/Apple-Icon.dds", "Apple", false));
}

UI_t::~UI_t()
{
	//clear fonts
	delete mpComicSans;
	mpComicSans = nullptr;
	delete mpAlgerian;
	mpAlgerian = nullptr;
	//clear sprite batch
	delete mpSpriteBatch;
	mpSpriteBatch = nullptr;
}

DirectX::SimpleMath::Vector2 UI_t::GetScreenSize()
{
	WinUtil& wu = WinUtil::Get();
	return { (float)wu.GetClientWidth(), (float)wu.GetClientHeight()};
}



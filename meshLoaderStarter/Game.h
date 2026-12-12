#ifndef GAME_H
#define GAME_H
#pragma once
//https://github.com/microsoft/DirectXTK/wiki/Adding-audio-to-your-project
//https://github.com/microsoft/DirectXTK/wiki/Creating-and-playing-sounds
#include <cstdlib>      //for random
#include <ctime>        //for seed

#include <future>
#include "SpriteBatch.h"
#include "SpriteFont.h"

#include "Mesh.h"
#include "Model.h"
#include "singleton.h"


#include "Snake.h"
#include "Camera_t.h"


enum InputValue
{
	INPUT_NONE,
	INPUT_A = 65,
	INPUT_D = 68,
	INPUT_S = 83,
	INPUT_W = 87,

	INPUT_a = 97,
	INPUT_d = 100,
	INPUT_s = 115,
	INPUT_w = 119
};


class Game : public Singleton<Game>
{
public:
	void Update(float dTime);
	void Render(float dTime);
	void Initialise();
	LRESULT WindowsMssgHandler(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

	//a camera we can push around the scene
	Camera_t mCamera;

	//stick all gameObjects in a vector and use an enum to index them
	std::vector<GameObject_t> mGameObjects;
	enum GameObjectID { FLOOR, ORANGE, SKYBOX, SEGMENT, TOTAL = SEGMENT + gPlayableArea+1 }; //always have segment as the penultimate for this logic to work

private:
	//end message has been selected to be displayed
	bool mGameOverDisplayed = false;
	//map
	Map_t mMap;
	//inputs
	char lastKeyPress = ' ';
	InputValue lastValidInput = INPUT_NONE;
	//player
	Snake_t mPlayer;
	//apple
	short2 applePos = { 1,1 };
	//game management
	const float delay = 0.15f;     //i want 0.15f for a good speed for the snake to move
	float elapsedSecs = 0.0f;
	const float respawnDelay = 8;



	//load all models
	void LoadGameObjects();
	//separate out in-game rendering
	void RenderGame(float dTime);
	//restart game
	void Reset();
	
	//returns true if wasd was pressed
	//also converts the last input key into a direction for the snake
	bool TakeInputKey();	
	//register which end message should be displayed
	void OutputQuitMessage();
	//get the play state of the game
	bool GameIsRunning();
	//factor all map collisions, and take action based on the collision between things
	void FactorCollisions(short2 nextPos);
	void GenerateRandomPos(short2&);
	//registers the apple in a new random position and moves the model too
	void RegenerateApple();
	
};

#endif

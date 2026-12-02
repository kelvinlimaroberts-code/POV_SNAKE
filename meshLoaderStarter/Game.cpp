// https://www.youtube.com/watch?v=zOljIjBJvRI
//https://learn.microsoft.com/en-us/previous-versions/dd743680(v=vs.85)
//Music written by Luca Charlie Mellor



#include "WindowUtils.h"
#include "D3D.h"
#include "Game.h"
#include "GeometryBuilder.h"




using namespace std;
using namespace DirectX;
using namespace DirectX::SimpleMath;

/*quick way to configure a model
* m - IN/OUT model
* source - IN mesh to use
* scale/pos/rot - IN
*/
void Setup(GameObject_t& gameObj, Mesh_t& source, const Vector3& scale, const Vector3& pos, const Vector3& rot)
{
	gameObj.Initialise(source);
	gameObj.GetScale() = scale;
	gameObj.SetPosition(pos);
	gameObj.GetRotation() = rot;
}

//same as above, but most of the time we want a uniform scale
void Setup(GameObject_t& gameObj, Mesh_t& source, float scale, const Vector3& pos, const Vector3& rot)
{
	Setup(gameObj, source, Vector3(scale, scale, scale), pos, rot);
}


void Game::LoadGameObjects()
{
	MyD3D& d3d = WinUtil::Get().GetD3D();
	
	//create an array of TOTAL GameObjects
	GameObject_t m;
	mGameObjects.insert(mGameObjects.begin(), GameObjectID::TOTAL, m);
	//get a quad and cube mesh ready. also the dragon
	Mesh_t& quadMesh = BuildQuad(d3d.GetMeshMgr());
	Mesh_t& cubeMesh = BuildCube(d3d.GetMeshMgr());
	Mesh_t& appleMesh = d3d.GetMeshMgr().CreateMesh("apple");
	appleMesh.CreateFrom("data/snakeStuff/apple.fbx", d3d);
	Mesh_t& sphereMesh = d3d.GetMeshMgr().CreateMesh("sphere");
	sphereMesh.CreateFrom("data/snakeStuff/sphere.obj", d3d);

	Material_t mat; //a temporary place to hold material data when we are initialising

	//quad wood floor
	Setup(mGameObjects[GameObjectID::FLOOR], quadMesh, Vector3(gridSize/2-1, 1, gridSize/2-1), Vector3(0, -0.6f, 0), Vector3(0, 0, 0));
	mat = mGameObjects[GameObjectID::FLOOR].GetMesh().GetSubMesh(0).material;
	mat.gfxData.Set(Vector4(0.9f, 0.8f, 0.8f, 0), Vector4(0.9f, 0.8f, 0.8f, 0), Vector4(0.9f, 0.8f, 0.8f, 1));
	mat.pTextureRV = d3d.GetCache().LoadTexture(&d3d.GetDevice(), "floor.dds");
	mat.texture = "floor.dds";
	mGameObjects[GameObjectID::FLOOR].SetOverrideMat(&mat);
	mGameObjects[GameObjectID::FLOOR].SetActive();

	////back wall
	//Setup(mGameObjects[GameObjectID::BACK_WALL], quadMesh, Vector3(3, 1, 1.5f), Vector3(0, 0.5f, 3), Vector3(-PI/2, 0, 0));
	//mat.gfxData.Set(Vector4(1, 1, 1, 0), Vector4(1, 1, 1, 0), Vector4(1, 1, 1, 1));
	//mat.pTextureRV = d3d.GetCache().LoadTexture(&d3d.GetDevice(),"wall.dds");
	//mat.texture = "wall.dds";
	//mGameObjects[GameObjectID::BACK_WALL].SetOverrideMat(&mat);

	////left wall
	//Setup(mGameObjects[GameObjectID::LEFT_WALL], quadMesh, Vector3(3, 1, 1.5f), Vector3(-3, 0.5f, 0), Vector3(-PI/2, -PI/2, 0));
	//mGameObjects[GameObjectID::LEFT_WALL].SetOverrideMat(&mat);

	//the sun
	d3d.GetFX().SetupDirectionalLight(0, true, Vector3(-0.7f, -0.7f, 0.7f), Vector3(0.47f, 0.47f, 0.47f), Vector3(0.15f, 0.15f, 0.15f), Vector3(0.25f, 0.25f, 0.25f));

	//the apple
	Setup(mGameObjects[GameObjectID::ORANGE], appleMesh, 1, Short2ToVec3(applePos) , Vector3(0, 0, 0));
	mat.gfxData.Set(Vector4(1, 0.f, 0.f, 0), Vector4(1, 0.5f, 0.5f, 0), Vector4(1, 1, 1, 1)); //red
	mGameObjects[GameObjectID::ORANGE].SetOverrideMat(&mat);
	mGameObjects[GameObjectID::ORANGE].SetActive();

	
	//the segments
	//set up head segment
	Setup(mGameObjects[GameObjectID::SEGMENT], sphereMesh, 0.5f, Short2ToVec3(player.GetPosition()), Vector3(0, 0, 0));
	mat = mGameObjects[GameObjectID::SEGMENT].GetMesh().GetSubMesh(0).material;
	Vector4 diff, amb, spec;
	diff = Vector4(0.2f, 0.9f, 0.2f, 0);
	amb = Vector4(0.4f, 0.9f, 0.7f, 0);
	spec = Vector4(0.5f, 0.7f, 0.7f, 1);
	mat.gfxData.Set(diff, amb , spec); //green
	mGameObjects[GameObjectID::SEGMENT].SetOverrideMat(&mat);
	mGameObjects[GameObjectID::SEGMENT].SetActive();
	player.BodyParts[0] = &mGameObjects[GameObjectID::SEGMENT]; //put the segment body object into the array of body parts
	//set up body segments
	for (size_t i = 1; i < GameObjectID::TOTAL - GameObjectID::SEGMENT; i++)
	{
		Setup(mGameObjects[GameObjectID::SEGMENT + i], sphereMesh, 0.5f, Vector3(-2,-2,-2), Vector3(0, 0, 0));
		diff.z = (i / (float)(GameObjectID::TOTAL - GameObjectID::SEGMENT)); //make it more blue towards the end of the snake
		mat.gfxData.Set(diff, amb, spec); //custom colour
		mGameObjects[GameObjectID::SEGMENT + i].SetOverrideMat(&mat);
		//mGameObjects[GameObjectID::SEGMENT + i].SetActive();
		player.BodyParts[i] = &mGameObjects[GameObjectID::SEGMENT + i]; //put the segment body object into the array of body parts
	}

}

void Game::Initialise()
{
	srand(time(0));   //generate seed
	//identify GRID items ON INIT
	RegenerateApple();

	//create objects for font rendering
	MyD3D& d3d = WinUtil::Get().GetD3D();
	mpFontBatch = new SpriteBatch(&d3d.GetDeviceCtx());
	assert(mpFontBatch);
	mpFont = new SpriteFont(&d3d.GetDevice(), L"../bin/data/fonts/algerian.spritefont");
	assert(mpFont);


	LoadGameObjects();

	//load sounds manager
	AUDIO_ENGINE_FLAGS eflags = AudioEngine_Default;
#ifdef _DEBUG
	eflags |= AudioEngine_Debug;
#endif
	m_audEngine = std::make_unique<AudioEngine>(eflags);

	//load music
	m_backingTrack = std::make_unique<SoundEffect>(m_audEngine.get(), L"data/Sounds/goofy ahh beat.wav");
	m_backingTrack->Play();
}

void Game::Release()
{
	if (m_audEngine)
	{
		m_audEngine->Suspend();
	}
	//tidy up
	delete mpFontBatch;
	mpFontBatch = nullptr;
	delete mpFont;
	mpFont = nullptr;
}



void Game::Update(float dTime)
{
	if (GameIsRunning())
	{
		elapsedSecs += dTime;
		player.MoveCamera(mCamera, elapsedSecs, delay);

		//continue to update after the delay timer is up
		if ( elapsedSecs > delay)
		{
			TakeInputKey();
			short2 nextPos = player.GetPosition();
			if (player.HasLife())
			{
				if (player.UpdateDesiredPos(nextPos))
				{
					player.MoveSnake(nextPos, map);
				}
			}
			FactorCollisions(nextPos);
			elapsedSecs = 0.f;
		}


		//original idea
		
		

		//elapsedSecs += dTime;
		////continue to update after the delay timer is up
		//if ( elapsedSecs > delay)
		//{
		//	if (player.UpdateDesiredPos(nextPos))
		//	{
		//      TakeInputKey();
		//      short2 nextPos = player.GetPosition();
		//		FactorCollisions(nextPos);
		//		player.MoveSnake(nextPos, map, mCamera);
		//	}
		//	elapsedSecs = 0.f;
		//}

		

	}
	else
	{
		OutputQuitMessage();
	}
	
}

void Game::Render(float dTime)
{
	RenderGame(dTime); //separate it out? assuming other things will be added
}

void Game::RenderGame(float dTime)
{
	MyD3D& d3d = WinUtil::Get().GetD3D();
	d3d.BeginRender(Colours::Black);

	float alpha = 0.5f + sinf(mAngle * 2)*0.5f;

	//setup camera and projections, prep shaders
	d3d.GetFX().SetPerFrameConsts(d3d.GetDeviceCtx(), mCamera.GetPositionRef());
	CreateViewMatrix(d3d.GetFX().GetViewMatrix(), mCamera.GetPositionRef(), mCamera.GetTargetRef() , Vector3(0, 1, 0));
	CreateProjectionMatrix(d3d.GetFX().GetProjectionMatrix(), 0.25f*PI, WinUtil::Get().GetAspectRatio(), 1, 1000.f);
	Matrix w = Matrix::CreateRotationY(sinf(mAngle));
	d3d.GetFX().SetPerObjConsts(d3d.GetDeviceCtx(), w);


	//debugging check
	//only render the head if in debug mode, otherwise it gets in the way
	mGameObjects[SEGMENT].SetActive(mCamera.isInDebug() || player.GetDirection()==NO_DIR);

	//render all Active Game Objects
	for (size_t i = 0; i < mGameObjects.size(); i++)
	{
		if (mGameObjects[i].GetIsActive())
		{
			d3d.GetFX().Render(mGameObjects[i]);
		}
	}

	d3d.EndRender();
}

//push the camera around and check for exit
LRESULT Game::WindowsMssgHandler(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	const float camInc = 200.f * GetElapsedSec();
	//do something game specific here
	switch (msg)
	{
		// Respond to a keyboard event.
	case WM_CHAR:
		lastKeyPress = wParam;
		switch (wParam)
		{
		case 27:
		case 'q':
		case 'Q':
			PostQuitMessage(0);
			return 0;
		case ' ':
			mCamera.ToggleDebugMode();
			mCamera.Relocate();
			break;
		}
	}
	//default message handling (resize window, full screen, etc)
	return WinUtil::Get().DefaultMssgHandler(hwnd, msg, wParam, lParam);
}


void Game::TakeInputKey()
{
	//if (the player hasnt selected a direction yet on the start of the game)
	//	then keep inputs as original NWSE to WASD
	//else // we must be in POV Mode
	//	W and S dont matter
	//	A and D change their outcome based on the current direction

	if (player.GetDirection() == NO_DIR || mCamera.isInDebug())
	{
		switch ((InputValue)lastKeyPress)
		{
		case INPUT_A:
		case INPUT_a:
			if (player.GetDirection() != EAST_DIR)
			{
				player.GetDirection() = WEST_DIR;
			}
			break;
		case INPUT_D:
		case INPUT_d:
			if (player.GetDirection() != WEST_DIR)
			{
				player.GetDirection() = EAST_DIR;
			}
			break;
		case INPUT_S:
		case INPUT_s:
			if (player.GetDirection() != NORTH_DIR)
			{
				player.GetDirection() = SOUTH_DIR;
			}
			break;
		case INPUT_W:
		case INPUT_w:
			if (player.GetDirection() != SOUTH_DIR)
			{
				player.GetDirection() = NORTH_DIR;
			}
			break;
		}
	}
	else
	{
		switch (player.GetDirection())
		{
		case NORTH_DIR:
			switch ((InputValue)lastKeyPress)
			{
			case INPUT_A:
			case INPUT_a:
				player.GetDirection() = WEST_DIR;
				break;
			case INPUT_D:
			case INPUT_d:
				player.GetDirection() = EAST_DIR;
				break;
			}
			break;
		case WEST_DIR:
			switch ((InputValue)lastKeyPress)
			{
			case INPUT_A:
			case INPUT_a:
				player.GetDirection() = SOUTH_DIR;
				break;
			case INPUT_D:
			case INPUT_d:
				player.GetDirection() = NORTH_DIR;
				break;
			}
			break;
		case EAST_DIR:
			switch ((InputValue)lastKeyPress)
			{
			case INPUT_A:
			case INPUT_a:
				player.GetDirection() = NORTH_DIR;
				break;
			case INPUT_D:
			case INPUT_d:
				player.GetDirection() = SOUTH_DIR;
				break;
			}
			break;
		case SOUTH_DIR:
			switch ((InputValue)lastKeyPress)
			{
			case INPUT_A:
			case INPUT_a:
				player.GetDirection() = EAST_DIR;
				break;
			case INPUT_D:
			case INPUT_d:
				player.GetDirection() = WEST_DIR;
				break;
			}
			break;
		}
	}
	lastKeyPress = ' ';
}

void Game::OutputQuitMessage()
{
	if (player.GetScore() >= gridSize * gridSize)
	{
		//display you win yippee
	}
	else
	{
		//rip bozo
		//std::cout << "game over. score = " << player.GetScore();
	}
	if (!mCamera.isInDebug()) //set to debug mode so we can see the birdseye view
	{
		mCamera.SetDebugMode(true);
		mCamera.Relocate();
	}
}

bool Game::GameIsRunning()
{
	return player.HasLife() && player.GetScore()<gridSize*gridSize;
}


void Game::FactorCollisions(short2 nextPos)
{
	//now check collisions between things
		//check wall collision
	switch (map.GetIdentityOfItem(nextPos))
	{
	case WALL:
		player.HasLife() = false;
		break;
	case APPLE:
		map.AppleEaten() = true;
		//PlaySound(TEXT("data/Sounds/CRUNCH.wav"), NULL, SND_FILENAME | SND_ASYNC | SND_NOSTOP);
		RegenerateApple();
		++player;
		break;
	case SNAKE_BODY:
		player.HasLife() = false;
		break;
	}
}



void Game::GenerateRandomPos(short2& pos)
{
	//return x and y as a value between 1 and gridSize-1
	pos.x = (rand() % gridSize - 1) + 1;
	pos.y = (rand() % gridSize - 1) + 1;
}

void Game::RegenerateApple()
{
	if (map.AppleEaten())
	{
		short2 prevPos = applePos;
		do
		{
			GenerateRandomPos(applePos);
			// make sure that the desired new position for the apple is in an empty spot
		} while (map.GetIdentityOfItem(applePos) != GridItem::EMPTY);  
		map.UnidentifyItem(prevPos);
		map.IdentifyAsItem(APPLE, applePos);

		if (mGameObjects.size() > 0) //check if there is a possible game object to move?
		{
			if (mGameObjects[GameObjectID::ORANGE].GetIsActive()) //move the game object if it is active
			{
				mGameObjects[GameObjectID::ORANGE].SetPosition(Short2ToVec3(applePos));
			}
		}
		map.AppleEaten() = false;
	}
}



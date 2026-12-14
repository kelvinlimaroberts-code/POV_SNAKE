// https://github.com/microsoft/DirectXTK/wiki/Creating-and-playing-sounds
//Music written by Luca Charlie Mellor



#include "WindowUtils.h"
#include "D3D.h"
#include "Game.h"
#include "GeometryBuilder.h"
#include "AudioManager_t.h"
#include "UI_t.h"




using namespace std;
using namespace DirectX;
using namespace DirectX::SimpleMath;

/*quick way to configure a gameObject
* gameObj - IN/OUT gameObject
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
	//get a quad and cube mesh ready. also the my other models
	Mesh_t& quadMesh = BuildQuad(d3d.GetMeshMgr());
	Mesh_t& cubeMesh = BuildCube(d3d.GetMeshMgr());
	Mesh_t& appleMesh = d3d.GetMeshMgr().CreateMesh("apple");
	appleMesh.CreateFrom("data/snakeStuff/apple.fbx", d3d);
	Mesh_t& sphereMesh = d3d.GetMeshMgr().CreateMesh("sphere");
	sphereMesh.CreateFrom("data/snakeStuff/sphere.obj", d3d);
	Mesh_t& skyMesh = d3d.GetMeshMgr().CreateMesh("sky");
	skyMesh.CreateFrom("data/snakeStuff/inverted-sphere.obj", d3d);

	Material_t mat; //a temporary place to hold material data when we are initialising

	//defaults
	Vector3 defaultPosition(0, 0, 0);
	Vector3 defaultRotation(0, 0, 0);


	//quad wood floor
	Vector3 floorSize(gGridSize / 2 - 1, 1, gGridSize / 2 - 1);
	Vector3 floorPos(0, -0.6f, 0);
	Setup(mGameObjects[GameObjectID::FLOOR], quadMesh, floorSize, floorPos, defaultRotation);
	mat = mGameObjects[GameObjectID::FLOOR].GetMesh().GetSubMesh(0).material;
	Vector4 floorDiffuse(0.9f, 0.8f, 0.8f, 0);
	Vector4 floorAmbient(0.9f, 0.8f, 0.8f, 0);
	Vector4 floorSpecular(0.9f, 0.8f, 0.8f, 1);
	mat.gfxData.Set(floorDiffuse, floorAmbient, floorSpecular);
	mat.pTextureRV = d3d.GetCache().LoadTexture(&d3d.GetDevice(), "floor.dds");
	mat.texture = "floor.dds";
	mGameObjects[GameObjectID::FLOOR].SetOverrideMat(&mat);
	mGameObjects[GameObjectID::FLOOR].SetActive();

	//sky
	float skyScale = 128.f;
	Setup(mGameObjects[GameObjectID::SKYBOX], skyMesh, skyScale, defaultPosition, defaultRotation);
	mat = mGameObjects[GameObjectID::SKYBOX].GetMesh().GetSubMesh(0).material;
	Vector4 skyDiffuse(0.9f, 0.8f, 0.8f, 0);
	Vector4 skyAmbient = skyDiffuse;
	Vector4 skySpecular(0.9f, 0.8f, 0.8f, 1);
	mat.gfxData.Set(skyDiffuse, skyAmbient, skySpecular);
	mat.pTextureRV = d3d.GetCache().LoadTexture(&d3d.GetDevice(), "snakeStuff/jungle.dds");
	mat.texture = "snakeStuff/jungle.dds";
	mGameObjects[GameObjectID::SKYBOX].SetOverrideMat(&mat);
	mGameObjects[GameObjectID::SKYBOX].SetActive();


	//the sun
	Vector3 sunDirection(-0.7f, -0.7f, 0.7f);
	Vector3 sunDiffuse(0.47f, 0.47f, 0.47f);
	Vector3 sunAmbient(0.5f, 0.5f, 0.5f);
	Vector3 sunSpecular(0.25f, 0.25f, 0.25f);
	d3d.GetFX().SetupDirectionalLight(0, true, sunDirection,sunDiffuse , sunAmbient, sunSpecular );

	//the apple
	float appleScale = 1.f;
	Vector3 applePosition = Short2ToVec3(applePos);
	Setup(mGameObjects[GameObjectID::ORANGE], appleMesh, 1, applePosition , defaultRotation);
	Vector4 appleDiffuse(1, 0.f, 0.f, 0);
	Vector4 appleAmbient(1, 0.5f, 0.5f, 0);
	Vector4 appleSpecular(1, 1, 1, 1);
	mat.gfxData.Set(appleDiffuse, appleAmbient, appleSpecular); //red
	mGameObjects[GameObjectID::ORANGE].SetOverrideMat(&mat);
	mGameObjects[GameObjectID::ORANGE].SetActive();
	
	//THE SEGMENTS
	//set up head segment
	float snakeScale = 0.5f;
	Vector3 snakePosition(Short2ToVec3(mPlayer.GetPosition()));
	Setup(mGameObjects[GameObjectID::SEGMENT], sphereMesh, snakeScale, snakePosition , defaultRotation);
	mat = mGameObjects[GameObjectID::SEGMENT].GetMesh().GetSubMesh(0).material;
	Vector4 snakeDiffuse, snakeAmbient, snakeSpecular;
	snakeDiffuse = Vector4(0.2f, 0.9f, 0.2f, 0);
	snakeAmbient = Vector4(0.4f, 0.9f, 0.7f, 0);
	snakeSpecular = Vector4(0.5f, 0.7f, 0.7f, 1);
	mat.gfxData.Set(snakeDiffuse, snakeAmbient , snakeSpecular); //green
	mGameObjects[GameObjectID::SEGMENT].SetOverrideMat(&mat);
	mGameObjects[GameObjectID::SEGMENT].SetActive();
	mPlayer.BodyParts[0] = &mGameObjects[GameObjectID::SEGMENT]; //put the segment body object into the array of body parts
	//set up body segments
	Vector3 segmentPosition(-2,-2,-2);
	for (size_t i = 1; i < GameObjectID::TOTAL - GameObjectID::SEGMENT; i++)
	{
		Setup(mGameObjects[GameObjectID::SEGMENT + i], sphereMesh, snakeScale, segmentPosition, defaultRotation);
		snakeDiffuse.z = (i / (float)(GameObjectID::TOTAL - GameObjectID::SEGMENT)); //make it more blue towards the end of the snake
		mat.gfxData.Set(snakeDiffuse, snakeAmbient, snakeSpecular); //custom colour
		mGameObjects[GameObjectID::SEGMENT + i].SetOverrideMat(&mat);
		mPlayer.BodyParts[i] = &mGameObjects[GameObjectID::SEGMENT + i]; //put the segment body object into the array of body parts
	}

}

void Game::Initialise()
{
	srand(time(0));   //generate seed
	//identify GRID items ON INIT
	RegenerateApple();
	AudioManager_t::Instance().PlayMusic();
	LoadGameObjects();
}




void Game::Update(float dTime)
{
	elapsedSecs += dTime;
	if (GameIsRunning())
	{
		mPlayer.MoveCamera(mCamera, elapsedSecs, delay);
		//continue to update after the delay timer is up
		if ( elapsedSecs > delay)
		{
			TakeInputKey();
			short2 nextPos = mPlayer.GetPosition();
			if (mPlayer.HasLife())
			{
				if (mPlayer.UpdateDesiredPos(nextPos))
				{
					mPlayer.MoveSnake(nextPos, mMap);
				}
			}
			FactorCollisions(nextPos);
			elapsedSecs = 0.f;
		}
	}
	else
	{
		if (!mGameOverDisplayed)
		{
			//if the game over message hasn't already been displayed yet, then show it
			//otherwise don't, because it only needs to be calculated/displayed once
			OutputQuitMessage();
			TakeInputKey();
		}
		if (elapsedSecs > respawnDelay && TakeInputKey())
		{
			//reset game if any key pressed after the respawn timer
			Reset();
			elapsedSecs = 0.f;
		}
	}
	
}

void Game::Render(float dTime)
{
	RenderGame(dTime); //separate it out? assuming other things will be added
}

void Game::RenderGame(float dTime)
{
	MyD3D& d3d = WinUtil::Get().GetD3D();
	d3d.BeginRender(Colours::Black); //start all d3d rendering


	//setup camera and projections, prep shaders
	d3d.GetFX().SetPerFrameConsts(d3d.GetDeviceCtx(), mCamera.GetPositionRef());
	CreateViewMatrix(d3d.GetFX().GetViewMatrix(), mCamera.GetPositionRef(), mCamera.GetTargetRef() , Vector3(0, 1, 0));
	CreateProjectionMatrix(d3d.GetFX().GetProjectionMatrix(), 0.25f*PI, WinUtil::Get().GetAspectRatio(), 1, 1000.f);

	//should render skybox check
	//i only want to render when the player is actually playing the game
	mGameObjects[SKYBOX].SetActive(!(mCamera.isInDebug() || mPlayer.GetDirection() == NO_DIR) && GameIsRunning());


	//debugging check
	//only render the head if in debug mode, otherwise it gets in the way
	mGameObjects[SEGMENT].SetActive((mCamera.isInDebug() || mPlayer.GetDirection()==NO_DIR) && GameIsRunning());

	//render all Active Game Objects
	for (size_t i = 0; i < mGameObjects.size(); i++)
	{
		if (mGameObjects[i].GetIsActive())
		{
			d3d.GetFX().Render(mGameObjects[i]);
		}
	}


	//ui logic. always do this last
	UI_t::Instance().BeginRender(); //start UI rendering
	if (!GameIsRunning())				
	{
		UI_t::Instance().WriteGameOverMessage();		//display end message
	}
	if (mPlayer.GetDirection() == NO_DIR || (mGameOverDisplayed && elapsedSecs > respawnDelay)) 
	{
		UI_t::Instance().WriteStartMessage();			//display start message
	}
	else
	{
	}
		UI_t::Instance().WriteScore(mPlayer.GetScore());	//display score
	UI_t::Instance().EndRender(); //end UI rendering
	d3d.EndRender(); //end all d3d rendering
}

void Game::Reset()
{
	mGameOverDisplayed = false;
	mPlayer.ResetSnake();
	mMap.ClearMap();
	RegenerateApple();
	AudioManager_t::Instance().PlayMusic();
	mCamera.SetDebugMode(false);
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



bool Game::TakeInputKey()
{
	//return true if wasd pressed

	//if (the player hasnt selected a direction yet on the start of the game)
	//	then keep inputs as original NWSE to WASD
	//else // we must be in POV Mode
	//	W and S dont matter
	//	A and D change their outcome based on the current direction
	bool wasdPressed = true;
	if (mPlayer.GetDirection() == NO_DIR || mCamera.isInDebug())
	{
		switch ((InputValue)lastKeyPress)
		{
		case INPUT_A:
		case INPUT_a:
			if (mPlayer.GetDirection() != EAST_DIR)
			{
				mPlayer.SetDirection(WEST_DIR);
			}
			break;
		case INPUT_D:
		case INPUT_d:
			if (mPlayer.GetDirection() != WEST_DIR)
			{
				mPlayer.SetDirection(EAST_DIR);
			}
			break;
		case INPUT_S:
		case INPUT_s:
			if (mPlayer.GetDirection() != NORTH_DIR)
			{
				mPlayer.SetDirection(SOUTH_DIR);
			}
			break;
		case INPUT_W:
		case INPUT_w:
			if (mPlayer.GetDirection() != SOUTH_DIR)
			{
				mPlayer.SetDirection(NORTH_DIR);
			}
			break;
		default:
			wasdPressed = false;
		}
	}
	else
	{
		switch (mPlayer.GetDirection())
		{
		case NORTH_DIR:
			switch ((InputValue)lastKeyPress)
			{
			case INPUT_A:
			case INPUT_a:
				mPlayer.SetDirection(WEST_DIR);
				break;
			case INPUT_D:
			case INPUT_d:
				mPlayer.SetDirection(EAST_DIR);
				break;
			default:
				wasdPressed = false;
			}
			break;
		case WEST_DIR:
			switch ((InputValue)lastKeyPress)
			{
			case INPUT_A:
			case INPUT_a:
				mPlayer.SetDirection(SOUTH_DIR);
				break;
			case INPUT_D:
			case INPUT_d:
				mPlayer.SetDirection(NORTH_DIR);
				break;
			default:
				wasdPressed = false;
			}
			break;
		case EAST_DIR:
			switch ((InputValue)lastKeyPress)
			{
			case INPUT_A:
			case INPUT_a:
				mPlayer.SetDirection(NORTH_DIR);
				break;
			case INPUT_D:
			case INPUT_d:
				mPlayer.SetDirection(SOUTH_DIR);
				break;
			default:
				wasdPressed = false;
			}
			break;
		case SOUTH_DIR:
			switch ((InputValue)lastKeyPress)
			{
			case INPUT_A:
			case INPUT_a:
				mPlayer.SetDirection( EAST_DIR);
				break;
			case INPUT_D:
			case INPUT_d:
				mPlayer.SetDirection(WEST_DIR);
				break;
			default:
				wasdPressed = false;
			}
			break;
		}
	}
	if (lastKeyPress == ' ')
		wasdPressed = false;
	lastKeyPress = ' ';
	return wasdPressed;
}

void Game::OutputQuitMessage()
{
	AudioManager_t::Instance().PlayMusic(false);
	if (mPlayer.GetScore() >= gPlayableArea)
	{
		AudioManager_t::Instance().PlaySFX(SFX::WIN);
		//display you win yippee
		UI_t::Instance().SetEndMsgAsWinMsg(true);
	}
	else
	{
		AudioManager_t::Instance().PlaySFX(SFX::LOSE);
		//rip bozo
		UI_t::Instance().SetEndMsgAsWinMsg(false);
	}

	if (!mCamera.isInDebug()) //set to debug mode so we can see the birdseye view
	{
		mCamera.SetDebugMode(true);
		mCamera.Relocate();
	}

	mGameOverDisplayed = true;
}

bool Game::GameIsRunning()
{
	return mPlayer.HasLife() && mPlayer.GetScore()<(gPlayableArea);
}


void Game::FactorCollisions(short2 nextPos)
{
	//now check collisions between things
		//check wall collision
	switch (mMap.GetIdentityOfItem(nextPos))
	{
	case WALL:
	case SNAKE_BODY:
		mPlayer.HasLife() = false;
		break;
	case APPLE:
		RegenerateApple();
		AudioManager_t::Instance().PlaySFX(SFX::CRUNCH);
		++mPlayer;
		break;
	}
}



void Game::GenerateRandomPos(short2& pos)
{
	//return x and y as a value between 1 and gridSize-1
	pos.x = (rand() % gGridSize - 1) + 1;
	pos.y = (rand() % gGridSize - 1) + 1;
}

void Game::RegenerateApple()
{
	short2 prevPos = applePos;
	do
	{
		GenerateRandomPos(applePos);
		// make sure that the desired new position for the apple is in an empty spot
	} while (mMap.GetIdentityOfItem(applePos) != GridItem::EMPTY);
	mMap.UnidentifyItem(prevPos);
	mMap.IdentifyAsItem(APPLE, applePos);

	if (mGameObjects.size() > 0) //check if there is a possible game object to move?
	{
		mGameObjects[GameObjectID::ORANGE].SetPosition(Short2ToVec3(applePos));
	}
}



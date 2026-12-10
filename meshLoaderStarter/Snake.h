#pragma once
#include "Map_t.h"

//https://www.geeksforgeeks.org/cpp/cpp-linked-list/
//https://www.geeksforgeeks.org/cpp/operator-overloading-cpp/

class GameObject_t; //forward declaration to allow for pointers
class Camera_t;

class Snake_t
{
public:
	Snake_t();
	~Snake_t();
	void ResetSnake();
	short2 GetPosition();
	short2 GetPreviousPosition();
	void MoveSnake(const short2& pos, Map_t& m);
	void MoveCamera(Camera_t& camera, const float timeTaken, const float timeToTake);
	bool UpdateDesiredPos(short2&);
	bool& HasLife();
	void SetDirection(DirectionValue dir);
	DirectionValue GetDirection();
	DirectionValue GetPreviousDirection();
	const int GetScore() const;

	Snake_t& operator++();
	Snake_t& operator--();

	static GameObject_t* BodyParts[gGridSize * gGridSize]; 
private:
	void IncrementScore();
	Segment_t* GetTail();
	Segment_t* mpHead = nullptr;
	void DestroyTail();


	bool alive = true;
	DirectionValue mCurrentDirection = NO_DIR;
	DirectionValue mPreviousDirection = NO_DIR;
	bool needTurnHead = false;
	int score = 0;
};




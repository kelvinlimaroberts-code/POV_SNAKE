#include "Snake.h"
#include "Model.h"
#include "Camera_t.h"
#include <cmath>

GameObject_t* Snake_t::BodyParts[gGridSize * gGridSize];

Snake_t::Snake_t()
{
	mpHead = new Segment_t(nullptr, 0);
	mpHead->SetID(SNAKE_HEAD);
    mpHead->SetPos({ gGridSize / 2, gGridSize / 2 });
}

Snake_t::~Snake_t()
{
    DestroyTail();
	delete mpHead;      //delete head
	mpHead = nullptr;
}

void Snake_t::ResetSnake()
{
    mpHead->SetPos({ gGridSize / 2, gGridSize / 2 });
    BodyParts[0]->SetPosition(Short2ToVec3(mpHead->GetPos()));
    for (size_t i = 1; i <= score; i++)
    {
        //world update body parts as a random place below the world
        BodyParts[i]->SetPosition(DirectX::SimpleMath::Vector3(-4,-4,-4)); 
    }
    DestroyTail();
    score = 0;
    SetDirection(DirectionValue::NO_DIR);
    alive = true;
}

void Snake_t::DestroyTail()
{
    while (GetTail()->pPrevSegment != nullptr) //check if the segment is the head
    {
        --*this;   //delete everything but the head in linked list
    }
}

short2 Snake_t::GetPosition()
{
    return mpHead->GetPos();
}

short2 Snake_t::GetPreviousPosition()
{
    return mpHead->GetPrevPos();
}

Snake_t& Snake_t::operator++() 
{
    IncrementScore();
	Segment_t* tail = GetTail();
	tail->pNextSegment = new Segment_t(tail, score);
    return *this;

}

Snake_t& Snake_t::operator--() 
{
	Segment_t* penultimatePiece = GetTail()->pPrevSegment;
	delete penultimatePiece->pNextSegment;
	penultimatePiece->pNextSegment = nullptr;
    return *this;
}

void Snake_t::MoveSnake(const short2& pos, Map_t& m)
{
    //work from head down the linked list
    mpHead->SetPos(pos);                                //object update head pos
    m.IdentifyAsItem(SNAKE_HEAD, pos);                  //map register head
    BodyParts[0]->SetPosition(Short2ToVec3(pos));       //world register head
    if (mpHead->pNextSegment != nullptr)                //if its not just the head
    {
        m.UnidentifyItem(mpHead->GetPrevPos());         //map deregister previous head position
        m.IdentifyAsItem(SNAKE_BODY, mpHead->GetPrevPos());//map register previous position as snake body
    }
    Segment_t* segmentIndex = mpHead;                   //index for navigating linked list
    int bodyIndex = 0;                                  //index for navigating body game objects
    while (segmentIndex->pNextSegment != nullptr)       //for the rest of the segments
    {
        //update the position of the next one with the previous position of the current selected (map register)
        segmentIndex->pNextSegment->SetPos(segmentIndex->GetPrevPos());

        //update world position of the next one, with the previous position of the one selected (world register)
        BodyParts[bodyIndex + 1]->SetPosition(Short2ToVec3(segmentIndex->GetPrevPos()));

        segmentIndex = segmentIndex->pNextSegment;      //update the index to be pointing at the next element
        bodyIndex++;                                    //update body index to look at next 
    }
    m.UnidentifyItem(segmentIndex->GetPrevPos());       //map deregister snake tail tip
}

void Snake_t::MoveCamera(Camera_t& camera, const float timeTaken, const float timeToTake)
{
    //MOVE THE CAMERA
    //have its target be the direction we want the snake to face

    //percentage the camera has moved across to the next tile
    float percentageMove = timeTaken / timeToTake;
    if (percentageMove > 1)
    {
        percentageMove = 1;
    }

    float2 oldCamPos = Short2ToFloat2(GetPreviousPosition());
    float2 newCamPos = Short2ToFloat2(GetPosition());
    newCamPos = LerpFloat2(oldCamPos, newCamPos, percentageMove);


    float2 newCamTrgt = newCamPos;
    switch (mCurrentDirection)                  //calculate new cam target
    {
    case NORTH_DIR:
        newCamTrgt.x--;
        break;
    case WEST_DIR:
        newCamTrgt.y--;
        break;
    case EAST_DIR:
        newCamTrgt.y++;
        break;
    case SOUTH_DIR:
        newCamTrgt.x++;
        break;
    default:
        newCamTrgt = { 4,4 };  //a random number to make sure that the cam target and the cam pos arnt the same
        break;
    }

    float2 oldCamTrgt = oldCamPos;
    switch (mPreviousDirection)                 //calculate old cam target
    {
    case NORTH_DIR:
        oldCamTrgt.x--;
        break;
    case WEST_DIR:
        oldCamTrgt.y--;
        break;
    case EAST_DIR:
        oldCamTrgt.y++;
        break;
    case SOUTH_DIR:
        oldCamTrgt.x++;
        break;
    default:
        oldCamTrgt = newCamTrgt;  //a random number to make sure that the cam target and the cam pos arnt the same
        break;
    }

    if (needTurnHead)
    {
        newCamTrgt = LerpFloat2(oldCamTrgt, newCamTrgt, percentageMove);
    }
    if (percentageMove == 1)
    {
        needTurnHead = false;
    }


    if (mCurrentDirection != NO_DIR) //after the player has selected to move
    {
        camera.Relocate(Float2ToVec3(newCamPos), Float2ToVec3(newCamTrgt));
    }
}



bool Snake_t::UpdateDesiredPos(short2& desiredNewPos)
{
    if (mCurrentDirection != NO_DIR)
    {
        switch (mCurrentDirection)
        {
        case NORTH_DIR:
            desiredNewPos.x--;
            break;
        case WEST_DIR:
            desiredNewPos.y--;
            break;
        case EAST_DIR:
            desiredNewPos.y++;
            break;
        case SOUTH_DIR:
            desiredNewPos.x++;
            break;
        default:
            break;
        }

        return true;
    }
    else
    {
        return false;
    }
}





bool& Snake_t::HasLife()
{
    return alive;
}

void Snake_t::SetDirection(DirectionValue dir)
{
    mPreviousDirection = mCurrentDirection;
    mCurrentDirection = dir;
    needTurnHead = true;
}

DirectionValue Snake_t::GetDirection()
{
    return mCurrentDirection;
}

DirectionValue Snake_t::GetPreviousDirection()
{
    return mPreviousDirection;
}

const int Snake_t::GetScore() const
{
    return score;
}

void Snake_t::IncrementScore()
{
    score++;
    BodyParts[score]->SetActive();
}

Segment_t* Snake_t::GetTail()
{
    Segment_t* pIndex = mpHead;                 //use this to read/write to list
    while (pIndex->pNextSegment != nullptr)     //does a segment have no more after it?
    {
        pIndex = pIndex->pNextSegment;			//go to next one, if there is one
    }
    return pIndex;								//return pointer to final segment object
}


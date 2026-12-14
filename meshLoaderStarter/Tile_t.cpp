#include "Tile_t.h"
#include "Model.h"

const GridItem& Tile_t::GetID() const 
{
	return id;
}

void Tile_t::SetID(GridItem i)
{
	id = i;
	switch (id)
	{
	case (EMPTY):
		displayValue = ' ';
		break;
	case (WALL):
		displayValue = 'W';
		break;
	case (APPLE):
		displayValue = 'a';
		break;
	case (SNAKE_HEAD):
		displayValue = 'S';
		break;
	case (SNAKE_BODY):
		displayValue = 's';
		break;
	default:
		displayValue = 'x';
	}
}

const char Tile_t::GetDisplayValue() const
{
	return displayValue;
}


//SEGMENT
Segment_t::Segment_t(Segment_t* prevSeg, const int bodyID) : pPrevSegment(prevSeg), BodyID(bodyID)
{
	SetID(SNAKE_BODY);
}

void Segment_t::SetPos(const short2& newPos)
{
	prevPos = pos;
	pos = newPos;
}

const short2 Segment_t::GetPos() const
{
	return pos;
}

const short2 Segment_t::GetPrevPos() const
{
	return prevPos;
}

const int Segment_t::GetBodyID() const
{
	return BodyID;
}




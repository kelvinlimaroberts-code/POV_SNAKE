#pragma once
#include "Tile_t.h"
class Map_t
{
public:
	Map_t();

	GridItem GetIdentityOfItem(short2);
	void IdentifyAsItem(GridItem item, short2);
	void UnidentifyItem(short2);
	bool& AppleEaten();
	char GetDisplayValueAt(short2 pos);

private:
	Tile_t mapGrid[gGridSize][gGridSize];
	bool appleEaten = true;
};




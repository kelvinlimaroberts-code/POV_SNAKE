#pragma once
#include "Tile_t.h"
class Map_t
{
public:
	Map_t();
	void ClearMap();
	GridItem GetIdentityOfItem(short2);
	void IdentifyAsItem(GridItem item, short2);
	void UnidentifyItem(short2);
	char GetDisplayValueAt(short2 pos);

private:
	Tile_t mapGrid[gGridSize][gGridSize];
};




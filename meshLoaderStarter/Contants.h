#pragma once
#include "D3DUtil.h"
//common data structures
struct short2
{
	short x;
	short y;
};

struct float2
{
	float x, y;
};


//MAP CONSTANTS
constexpr short tileSize = 1;

constexpr short gGridSize = 22;
constexpr short gPlayableArea = (gGridSize - 2) * (gGridSize - 2);


//TILE CONSTANTS
enum GridItem { EMPTY, WALL, APPLE, SNAKE_HEAD, SNAKE_BODY };

//direction
enum DirectionValue { NO_DIR, NORTH_DIR, WEST_DIR, EAST_DIR, SOUTH_DIR };


////useful funcs
static float2 Short2ToFloat2(short2 xy) { return float2{(float)xy.x, (float)xy.y}; }
static DirectX::SimpleMath::Vector3 Short2ToVec3(short2 xy) { return DirectX::SimpleMath::Vector3(xy.x - gGridSize / 2.f + tileSize / 2.f, 0, xy.y - gGridSize / 2.f + tileSize / 2.f); }
static DirectX::SimpleMath::Vector3 Float2ToVec3(float2 xy) { return DirectX::SimpleMath::Vector3(xy.x - gGridSize / 2.f + tileSize / 2.f, 0, xy.y - gGridSize / 2.f + tileSize / 2.f); }
static float2 LerpFloat2(float2 a, float2 b, float t)
{
	float2 result;
	result.x = a.x + t * (b.x - a.x);
	result.y = a.y + t * (b.y - a.y);
	return result;
}

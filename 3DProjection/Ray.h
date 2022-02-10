#pragma once

#include "Vector2.h"

class Ray 
{
public:
	Ray(Vector2 t_origin, Vector2 t_direction);
	~Ray() = default;

private:
	Vector2 origin;
	Vector2 direction;

public:
	Vector2 getOrigin() const { return origin; }
	Vector2 getDirection() const { return direction; }
};
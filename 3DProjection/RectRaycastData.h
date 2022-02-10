#pragma once

#include "Vector2.h"
#include "Ray.h"

struct RectRaycastData
{
public:
	RectRaycastData(bool t_didHit, Vector2 t_point, double t_distance, Ray t_ray);
	~RectRaycastData() = default;

public:
	bool didHit;
	Vector2 point;
	double distance;
	Ray ray;
};
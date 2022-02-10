#pragma once

#include <vector>

#include "Ray.h"
#include "Rect.h"
#include "RectRaycastData.h"

class Physics2D
{
public:
	static std::vector<Rect*> collidableRects;

public:
	static RectRaycastData rectRaycast(
		const Ray& t_ray,
		const double& t_maxDistance,
		const double& t_rectSize,
		const double& t_repeatDistace
	);

	static bool getDidCollide(const Rect& t_rect, const Ray& t_ray);
};
#include "RectRaycastData.h"

#include "Vector2.h"
#include "Ray.h"

RectRaycastData::RectRaycastData(bool t_didHit, Vector2 t_point, double t_distance, Ray t_ray)
	: didHit(t_didHit), point(t_point), distance(t_distance), ray(t_ray)
{
}
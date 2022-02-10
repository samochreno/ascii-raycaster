#include "Ray.h"

#include "Vector2.h"

Ray::Ray(Vector2 t_origin, Vector2 t_direction)
	: origin(t_origin), direction(t_direction.getNormalized())
{
}
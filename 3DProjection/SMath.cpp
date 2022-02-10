#include "SMath.h"

#include <math.h>

#include "Vector2.h"

namespace SMath
{
	Vector2 getRotationToDirection(double t_rotation)
	{
		Vector2 vec(sin(t_rotation * 0.0174532925), cos(t_rotation * 0.0174532925));
		return vec.getNormalized();
	}

	double wrap(double& t_value, double t_min, double t_max)
	{
		return t_value - t_max * floor((t_value - t_min) / t_max);
	}
}
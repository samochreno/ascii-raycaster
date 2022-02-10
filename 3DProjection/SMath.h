#pragma once

#include "Vector2.h"

namespace SMath
{
	Vector2 getRotationToDirection(double t_rotation);
	double wrap(double& t_value, double t_min, double t_max);
}
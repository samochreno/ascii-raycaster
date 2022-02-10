#pragma once

#include "Vector2.h"

class Player
{
public:
	Player();
	~Player() = default;

public:
	Vector2 position;
	double rotation;

private:
	const double moveSpeed;
	const double rotationSpeed;

public:
	void update(double t_ts);
};
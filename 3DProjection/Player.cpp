#include "Player.h"

#include <math.h>
#include <iostream>

#include "Game.h"
#include "Vector2.h"
#include "Input.h"
#include "SMath.h"

Player::Player()
	: position(Vector2(15, 15)), rotation(0), moveSpeed(20) ,rotationSpeed(180)
{
}

void Player::update(double t_ts)
{
	static double time = 0;

	time += t_ts;

	double horizontalAxis = 0;
	if (Input::getKey('A'))
		horizontalAxis -= 1;
	if (Input::getKey('D'))
		horizontalAxis += 1;

	double verticalAxis = 0;
	if (Input::getKey('S'))
		verticalAxis -= 1;
	if (Input::getKey('W'))
		verticalAxis += 1;

	rotation += horizontalAxis * t_ts * rotationSpeed;
	rotation = SMath::wrap(rotation, 0, 360);

	position += SMath::getRotationToDirection(rotation) * t_ts * moveSpeed * verticalAxis;
}

#include "Rect.h"

#include <iostream>

#include "Game.h"
#include "Vector2.h"

Rect::Rect(Vector2 t_position, Vector2 t_size)
	: position(t_position), size(t_size)
{
}

double Rect::getLeft() const
{
	return position.x - (size.x / 2);
}

double Rect::getRight() const
{
	return position.x + (size.x / 2);
}

double Rect::getTop() const
{
	return position.y + (size.y / 2);
}

double Rect::getBot() const
{
	return position.y - (size.y / 2);
}

bool Rect::doIntersect(const Rect& t_rect1, const Rect& t_rect2)
{
	if (
		t_rect1.getLeft() < t_rect2.getLeft() + t_rect2.getWidth() &&
		t_rect1.getLeft() + t_rect1.getWidth() > t_rect2.getLeft() &&
		t_rect1.getTop() < t_rect2.getTop() + t_rect2.getHeight() &&
		t_rect1.getHeight() + t_rect1.getTop() > t_rect2.getTop()
		)
		return true;
	else 
		return false;
}
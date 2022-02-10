#pragma once

#include "Vector2.h"

struct Rect
{
public:
	Rect(Vector2 t_position, Vector2 t_size);
	~Rect() = default;

public:
	Vector2 position;
	Vector2 size;

public:
	double getLeft() const;
	double getRight() const;
	double getTop() const;
	double getBot() const;

	double getWidth() const { return size.x; }
	double getHeight() const { return size.y; }

	static bool doIntersect(const Rect& t_rect1, const Rect& t_rect2);
};
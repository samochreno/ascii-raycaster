#include "Physics2D.h"

#include <vector>
#include <iostream>

#include "Game.h"
#include "Rect.h"
#include "RectRaycastData.h"

std::vector<Rect*> Physics2D::collidableRects = std::vector<Rect*>();

RectRaycastData Physics2D::rectRaycast(
	const Ray& t_ray,
	const double& t_maxDistance,
	const double& t_rectSize,
	const double& t_repeatDistace
)
{
	Vector2 position = t_ray.getOrigin();

	while (Vector2::getDistance(t_ray.getOrigin(), position) < t_maxDistance)
	{
		position += t_ray.getDirection() * t_repeatDistace;

		for (size_t i = 0; i < collidableRects.size(); i++)
		{
			if (Rect::doIntersect(*collidableRects[i], Rect(position, Vector2(t_rectSize, t_rectSize))))
			{
				while (Rect::doIntersect(*collidableRects[i], Rect(position, Vector2(t_rectSize, t_rectSize))))
					position -= t_ray.getDirection() / 10;

				Vector2 point = position + (t_ray.getDirection() * (t_rectSize / 2));

				return { true, point, Vector2::getDistance(t_ray.getOrigin(), point), t_ray};
			}
		}
	}

	return { false, Vector2::zero, 0, t_ray };
}

bool Physics2D::getDidCollide(const Rect& t_rect, const Ray& t_ray)
{
	Rect rayStartRect(t_ray.getOrigin(), t_rect.size);

	std::vector<Rect*>& collidableRects = Physics2D::collidableRects;
	size_t collidableRectsCount = collidableRects.size();
	for (size_t i = 0; i < collidableRectsCount; i++)
	{
		if (Rect::doIntersect(rayStartRect, *collidableRects[i])) // If was already inside, skip.
			continue;

		if (Rect::doIntersect(t_rect, *collidableRects[i]))
			return true;
	}

	return false;
};
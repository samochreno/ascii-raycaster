#include "Vector2.h"

#include <math.h>

const Vector2 Vector2::zero(0, 0);
const Vector2 Vector2::one(1, 1);
const Vector2 Vector2::up(0, 1);
const Vector2 Vector2::down(0, -1);
const Vector2 Vector2::left(-1, 0);
const Vector2 Vector2::right(1, 0);

const double Vector2::kEpsilon = 0.00001f;

Vector2::Vector2()
	: x(0), y(0)
{
}

Vector2::Vector2(double t_x, double t_y)
	: x(t_x), y(t_y)
{
}

double Vector2::getMagnitude() const
{
	return sqrt(x * x + y * y);
}

Vector2 Vector2::getNormalized() const
{
	double magnitude = getMagnitude();
	if (magnitude > kEpsilon)
		return *this / magnitude;
	else
		return Vector2::zero;
}

double Vector2::getDistance(const Vector2& t_a, const Vector2& t_b)
{
	double diff_x = t_a.x - t_b.x;
	double diff_y = t_a.y - t_b.y;
	return sqrt(diff_x * diff_x + diff_y * diff_y);
}

void Vector2::normalize()
{
	*this = this->getNormalized();
}

const Vector2 Vector2::operator+(const Vector2& t_other) const
{
	return Vector2(
		this->x + t_other.x,
		this->y + t_other.y
	);
}

const Vector2 Vector2::operator-(const Vector2& t_other) const
{
	return Vector2(
		this->x - t_other.x,
		this->y - t_other.y
	);
}

const Vector2 Vector2::operator*(const double& t_other) const
{
	return Vector2(
		this->x * t_other,
		this->y * t_other
	);
}

const Vector2 Vector2::operator/(const double& t_other) const
{
	return Vector2(
		this->x / t_other,
		this->y / t_other
	);
}

Vector2& Vector2::operator+=(const Vector2& t_other)
{
	*this = *this + t_other;
	return *this;
}

Vector2& Vector2::operator-=(const Vector2& t_other)
{
	*this = *this - t_other;
	return *this;
}

Vector2& Vector2::operator*=(const double& t_other)
{
	*this = *this * t_other;
	return *this;
}

Vector2& Vector2::operator/=(const double& t_other)
{
	*this = *this / t_other;
	return *this;
}

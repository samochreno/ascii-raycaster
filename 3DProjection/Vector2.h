#pragma once

class Vector2
{
public:
	Vector2();
	Vector2(double t_x, double t_y);
	~Vector2() = default;

public:
	double x;
	double y;

public:
	double getMagnitude() const;
	Vector2 getNormalized() const;
	static double getDistance(const Vector2& t_a, const Vector2& t_b);
	void normalize();

public:
	const Vector2 operator+(const Vector2& t_other) const;
	const Vector2 operator-(const Vector2& t_other) const;
	const Vector2 operator*(const double& t_other) const;
	const Vector2 operator/(const double& t_other) const;

	Vector2& operator+=(const Vector2& t_other);
	Vector2& operator-=(const Vector2& t_other);
	Vector2& operator*=(const double& t_other);
	Vector2& operator/=(const double& t_other);

public:
	static const Vector2 zero;
	static const Vector2 one;
	static const Vector2 up;
	static const Vector2 down;
	static const Vector2 left;
	static const Vector2 right;

private:
	static const double kEpsilon;
};
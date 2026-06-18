#pragma once

#include "Point.hpp"

struct Rectangle {
	float x;
	float y;
	float w;
	float h;

	Rectangle(float x, float y, float w, float h)
		: x(x), y(y), w(w), h(h) {}

	bool contains(const Point& point) const {
		return point.x >= x - w && point.x <= x + w &&
			   point.y >= y - h && point.y <= y + h;
	}

	bool intersects(const Rectangle& other) const {
		return !(other.x + other.w < x - w ||
				 other.x - other.w > x + w ||
				 other.y + other.h < y - h ||
				 other.y - other.h > y + h);
	}
};

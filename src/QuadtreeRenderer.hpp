#pragma once

#include "Quadtree.hpp"

#include <SFML/Graphics.hpp>

namespace render {

	inline void drawRectangle(sf::RenderWindow& window, const Rectangle& rect, sf::Color color) {
		sf::RectangleShape shape;
		shape.setSize(sf::Vector2f(rect.w * 2.f, rect.h * 2.f));
		shape.setPosition(rect.x - rect.w, rect.y - rect.h);
		shape.setFillColor(sf::Color::Transparent);
		shape.setOutlineColor(color);
		shape.setOutlineThickness(1.f);
		window.draw(shape);
	}

	inline void drawPoint(sf::RenderWindow& window, const Point& point, sf::Color color, float radius = 3.f) {
		sf::CircleShape shape(radius);
		shape.setPosition(point.x - radius, point.y - radius);
		shape.setFillColor(color);
		window.draw(shape);
	}

	inline void drawTree(sf::RenderWindow& window, const Quadtree& tree) {
		drawRectangle(window, tree.boundary(), sf::Color::White);
		for (const auto& point : tree.points())
			drawPoint(window, point, sf::Color::White);
		if (tree.isDivided()) {
			drawTree(window, *tree.northwest());
			drawTree(window, *tree.northeast());
			drawTree(window, *tree.southwest());
			drawTree(window, *tree.southeast());
		}
	}

	inline void drawQuery(sf::RenderWindow& window, const Quadtree& tree,
						  const Rectangle& range, sf::Color color = sf::Color::Green) {
		drawRectangle(window, range, color);
		for (const auto& point : tree.query(range))
			drawPoint(window, point, color);
	}

}  // namespace render

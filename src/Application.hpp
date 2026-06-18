#pragma once

#include "Quadtree.hpp"
#include "QuadtreeRenderer.hpp"

#include <SFML/Graphics.hpp>

namespace app {

struct Config {
	static constexpr unsigned windowWidth = 800;
	static constexpr unsigned windowHeight = 600;
	static constexpr unsigned framerate = 60;
	static constexpr float queryHalfWidth = 60.f;
	static constexpr float queryHalfHeight = 60.f;
};

class Application {
	public:
		Application()
			: window_(sf::VideoMode(Config::windowWidth, Config::windowHeight), "Quadtree"),
			  quadtree_(Rectangle(
				  Config::windowWidth / 2.f,
				  Config::windowHeight / 2.f,
				  Config::windowWidth / 2.f,
				  Config::windowHeight / 2.f)),
			  queryRange_(Config::windowWidth / 2.f, Config::windowHeight / 2.f,
						  Config::queryHalfWidth, Config::queryHalfHeight) {
			window_.setFramerateLimit(Config::framerate);
		}

		void run() {
			while (window_.isOpen()) {
				handleEvents();
				render();
			}
		}

	private:
		sf::RenderWindow window_;
		Quadtree quadtree_;
		Rectangle queryRange_;
		bool showQuery_ = false;

		void handleEvents() {
			sf::Event event;
			while (window_.pollEvent(event)) {
				if (event.type == sf::Event::Closed)
					window_.close();
				if (event.type == sf::Event::MouseButtonPressed) {
					quadtree_.insert(Point(
						static_cast<float>(event.mouseButton.x),
						static_cast<float>(event.mouseButton.y)));
				}
				if (event.type == sf::Event::KeyPressed &&
					event.key.code == sf::Keyboard::Q) {
					showQuery_ = !showQuery_;
				}
			}
		}

		void render() {
			window_.clear();
			render::drawTree(window_, quadtree_);
			if (showQuery_) {
				const sf::Vector2i mouse = sf::Mouse::getPosition(window_);
				queryRange_.x = static_cast<float>(mouse.x);
				queryRange_.y = static_cast<float>(mouse.y);
				render::drawQuery(window_, quadtree_, queryRange_);
			}
			window_.display();
		}
	};

}  // namespace app

#pragma once

#include "geometry/Rectangle.hpp"
#include "geometry/Point.hpp"

#include <memory>
#include <vector>

class Quadtree {
	public:
		explicit Quadtree(Rectangle boundary, int capacity = 4)
			: boundary_(std::move(boundary)), capacity_(capacity) {}

		Quadtree(const Quadtree&) = delete;
		Quadtree& operator=(const Quadtree&) = delete;

		bool insert(const Point& point) {
			if (!boundary_.contains(point))
				return false;
			if (!divided_) {
				if (static_cast<int>(points_.size()) < capacity_) {
					points_.push_back(point);
					return true;
				}
				subdivide();
			}
			return insertIntoChildren(point);
		}

		std::vector<Point> query(const Rectangle& range) const {
			std::vector<Point> found;
			queryRecursive(range, found);
			return found;
		}

		const Rectangle& boundary() const { return boundary_; }
		const std::vector<Point>& points() const { return points_; }
		bool isDivided() const { return divided_; }

		const Quadtree* northwest() const { return northwest_.get(); }
		const Quadtree* northeast() const { return northeast_.get(); }
		const Quadtree* southwest() const { return southwest_.get(); }
		const Quadtree* southeast() const { return southeast_.get(); }

	private:
		Rectangle boundary_;
		std::vector<Point> points_;
		int capacity_;
		bool divided_ = false;

		std::unique_ptr<Quadtree> northwest_;
		std::unique_ptr<Quadtree> northeast_;
		std::unique_ptr<Quadtree> southwest_;
		std::unique_ptr<Quadtree> southeast_;

		void subdivide() {
			const float x = boundary_.x;
			const float y = boundary_.y;
			const float w = boundary_.w;
			const float h = boundary_.h;
			northeast_ = std::make_unique<Quadtree>(Rectangle(x + w / 2, y - h / 2, w / 2, h / 2), capacity_);
			northwest_ = std::make_unique<Quadtree>(Rectangle(x - w / 2, y - h / 2, w / 2, h / 2), capacity_);
			southeast_ = std::make_unique<Quadtree>(Rectangle(x + w / 2, y + h / 2, w / 2, h / 2), capacity_);
			southwest_ = std::make_unique<Quadtree>(Rectangle(x - w / 2, y + h / 2, w / 2, h / 2), capacity_);
			divided_ = true;
			for (const auto& point : points_)
				insertIntoChildren(point);
			points_.clear();
		}

		bool insertIntoChildren(const Point& point) {
			return (northeast_ && northeast_->insert(point)) ||
				   (northwest_ && northwest_->insert(point)) ||
				   (southeast_ && southeast_->insert(point)) ||
				   (southwest_ && southwest_->insert(point));
		}

		void queryRecursive(const Rectangle& range, std::vector<Point>& found) const {
			if (!boundary_.intersects(range))
				return;
			for (const auto& point : points_) {
				if (range.contains(point))
					found.push_back(point);
			}
			if (divided_) {
				northwest_->queryRecursive(range, found);
				northeast_->queryRecursive(range, found);
				southwest_->queryRecursive(range, found);
				southeast_->queryRecursive(range, found);
			}
		}
};

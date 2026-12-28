#include "SVGElements.hpp"

namespace svg {

    // These must be defined!
    SVGElement::SVGElement() {}
    SVGElement::~SVGElement() {}

    Ellipse::Ellipse(const Color& fill,
                     const Point& center,
                     const Point& radii)
        : fill(fill), center(center), radii(radii) {}

    void Ellipse::draw(PNGImage& img) const {
        img.draw_ellipse(center, radii, fill);
    }

    void Ellipse::translate(const Point &offset) {
        center = center.translate(offset);
    }

    void Ellipse::scale(const Point &origin, int v) {
        center = center.scale(origin, v);
        // origin scale for radii is always 0, since it isnt a real point, just a clever way to store values
        radii = radii.scale({0,0}, v);
    }

    void Ellipse::rotate(const Point &origin, int degrees) {
        center = center.rotate(origin, degrees);
    }

    Circle::Circle(const Color& fill,
                   const Point& center,
                   const int radius)
        : Ellipse(fill, center, {radius, radius}) {}

    Polyline::Polyline(const Color& stroke,
                       const std::vector<Point>& points)
        : stroke(stroke), points(points) {}

    void Polyline::draw(PNGImage& img) const {
        for (size_t i = 0; i < points.size() - 1; i++) {
            img.draw_line(points[i], points[i + 1], stroke);
        }
    }

    void Polyline::translate(const Point &offset) {
        for (Point& p : points) {
            p = p.translate(offset);
        }
    }

    void Polyline::scale(const Point &origin, int v) {
        for (Point& p : points) {
            p = p.scale(origin, v);
        }
    }

    void Polyline::rotate(const Point &origin, int degrees) {
        for (Point& p : points) {
            p = p.rotate(origin, degrees);
        }
    }

    Line::Line(const Color& stroke,
               const Point& start,
               const Point& end)
        // not ambiguos since we there is only the constructor using vector
        : Polyline(stroke, {start, end}) {}

    Polygon::Polygon(const Color& fill,
                     const std::vector<Point>& points)
        : fill(fill), points(points) {}

    void Polygon::draw(PNGImage& img) const {
        img.draw_polygon(points, fill);
    }

    void Polygon::translate(const Point &offset) {
        for (Point& p : points) {
            p = p.translate(offset);
        }
    }

    void Polygon::scale(const Point &origin, int v) {
        for (Point& p : points) {
            p = p.scale(origin, v);
        }
    }

    void Polygon::rotate(const Point &origin, int degrees) {
        for (Point& p : points) {
            p = p.rotate(origin, degrees);
        }
    }

    Rect::Rect(const Color& fill,
               const Point& top_left,
               const Point& top_right,
               const Point& bottom_right,
               const Point& bottom_left)
        : fill(fill),
          top_left(top_left),
          top_right(top_right),
          bottom_right(bottom_right),
          bottom_left(bottom_left) {}

    void Rect::draw(PNGImage& img) const {
        std::vector<Point> points;
        points.push_back(top_left);
        points.push_back(top_right);
        points.push_back(bottom_right);
        points.push_back(bottom_left);

        img.draw_polygon(points, fill);
    }

    GroupElement::GroupElement(const std::vector<SVGElement*>& elements)
        : elements(elements) {}

    void GroupElement::draw(PNGImage& img) const {
        for (const auto& element : elements) {
            element->draw(img);
        }
    }

    void GroupElement::addElement(SVGElement* element) {
        elements.push_back(element);
    }

}

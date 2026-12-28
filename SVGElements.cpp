#include "SVGElements.hpp"

namespace svg {

    // These must be defined!
    SVGElement::SVGElement() {}
    SVGElement::~SVGElement() {}

    Ellipse::Ellipse(const Color& fill,
                     const Point& center,
                     const Point& radii)
        : fill(fill), center(center), radii(radii) {}

    Ellipse* Ellipse::clone() const {
        return new Ellipse(fill, center, radii);
    }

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

    Circle* Circle::clone() const {
        return new Circle(*this);
    }

    Polyline::Polyline(const Color& stroke,
                       const std::vector<Point>& points)
        : stroke(stroke), points(points) {}

    Polyline* Polyline::clone() const {
        return new Polyline(stroke, points);
    }

    void Polyline::draw(PNGImage& img) const {
        // this is safer than using i < points.size() - 1. the second cause an underflow problem when the polyline is empty (size_t goes to larger num instead of a negative)
        for (size_t i = 0; i + 1 < points.size(); i++) {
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

    Line* Line::clone() const {
        return new Line(*this);
    }

    Polygon::Polygon(const Color& fill,
                     const std::vector<Point>& points)
        : fill(fill), points(points) {}

    Polygon* Polygon::clone() const {
        return new Polygon(fill, points);
    }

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
               const int width,
               const int height)
        : Polygon(
            fill,
            {
                top_left,
                Point{top_left.x + width - 1, top_left.y},                      // top right
                Point{top_left.x + width - 1, top_left.y + height - 1},         // bottom right
                Point{top_left.x, top_left.y + height - 1}                      // bottom left
            }
        ) {}

    Rect* Rect::clone() const {
        return new Rect(*this);
    }

    // create an empty vector by default
    GroupElement::GroupElement() = default;

    GroupElement::GroupElement(const std::vector<SVGElement*>& elements)
        : elements(elements) {}

    GroupElement::~GroupElement() {
        for (auto element : elements) {
            delete element;
        }
    }

    GroupElement* GroupElement::clone() const {
        std::vector<SVGElement*> elements;

        for (const auto elem : this->elements) {
            elements.push_back(elem->clone());
        }

        return new GroupElement(elements);
    }

    void GroupElement::draw(PNGImage& img) const {
        for (const auto& element : elements) {
            element->draw(img);
        }
    }

    void GroupElement::rotate(const Point &origin, int degrees) {
        for (auto el : elements) {
            el->rotate(origin, degrees);
        }
    }

    void GroupElement::translate(const Point &offset) {
        for (auto el : elements) {
            el->translate(offset);
        }
    }

    void GroupElement::scale(const Point &origin, int v) {
        for (auto el : elements) {
            el->scale(origin, v);
        }
    }

    void GroupElement::addElement(SVGElement* element) {
        elements.push_back(element);
    }

    UseElement::UseElement(const SVGElement* svg) : element(svg->clone()) {}

    UseElement* UseElement::clone() const {
        return new UseElement(element);
    }

    UseElement::~UseElement() {
        delete element;
    }

    void UseElement::draw(PNGImage &img) const {
        element->draw(img);
    }

    void UseElement::translate(const Point &offset) {
        element->translate(offset);
    }

    void UseElement::scale(const Point &origin, int v) {
        element->scale(origin, v);
    }

    void UseElement::rotate(const Point &origin, int degrees) {
        element->rotate(origin, degrees);
    }
}

#include <sstream>
#include <stdexcept>
#include <vector>

#include "SVGElements.hpp"
#include "external/tinyxml2/tinyxml2.h"

using namespace std;
using namespace tinyxml2;

namespace svg {

    /**
     * Apply all found transformations
     *
     * @param element - SVGElement to be transformed
     * @param xml_elem - The original XML Node
     */
    void apply_transform(SVGElement* element, const XMLElement* xml_elem) {
        const char* transform_attr = xml_elem->Attribute("transform");
        if (transform_attr == nullptr) return;

        Point origin{0, 0};
        if (const char* transform_origin_attr = xml_elem->Attribute("transform-origin")) {
            istringstream origin_ss(transform_origin_attr);
            origin_ss >> origin.x >> origin.y;
        }

        // prepare string for parsing with iss
        string s = transform_attr;
        for (char& c : s) {
            if (c == '(' || c == ')' || c == ',') c = ' ';
        }

        istringstream iss(s);
        string op;
        while (iss >> op) {
            // read whitespace separated tokens
            if (op == "translate") {
                Point offset;
                iss >> offset.x >> offset.y;
                element->translate(offset);
            } else if (op == "scale") {
                int factor;
                iss >> factor;
                element->scale(origin, factor);
            } else if (op == "rotate") {
                int degrees;
                iss >> degrees;
                element->rotate(origin, degrees);
            }
        }
    }

    /**
     * Given a XMLElement, parse all points (int points attribute) to a vector<Point>
     */
    vector<Point> parse_points(const XMLElement* xml_elem) {
        vector<Point> points;
        istringstream pss(xml_elem->Attribute("points"));
        string point_str;
        while (pss >> point_str) {
            // prepare point str { x,y => x y}
            for (char& c : point_str) {
                if (c == ',') c = ' ';
            }

            istringstream nums(point_str);
            Point point;
            nums >> point.x >> point.y;

            points.push_back(point);
        }

        return points;
    }

    Circle* parse_circle(const XMLElement* xml_elem) {
        Color fill = parse_color(xml_elem->Attribute("fill"));

        Point center {
            xml_elem->IntAttribute("cx"),
            xml_elem->IntAttribute("cy")
        };
        int r = xml_elem->IntAttribute("r");

        Circle* circle = new Circle(fill, center, r);
        apply_transform(circle, xml_elem);

        return circle;
    }

    Ellipse* parse_ellipse(const XMLElement* xml_elem) {
        // center of the ellipse
        Point center {
            xml_elem->IntAttribute("cx"),
            xml_elem->IntAttribute("cy")
        };

        // ellipse radii
        Point radii {
            xml_elem->IntAttribute("rx"),
            xml_elem->IntAttribute("ry")
        };

        Color fill = parse_color(xml_elem->Attribute("fill"));

        Ellipse* ellipse = new Ellipse(fill, center, radii);
        apply_transform(ellipse, xml_elem);

        return ellipse;
    }

    Polyline* parse_polyline(const XMLElement* xml_elem) {
        Color fill = parse_color(xml_elem->Attribute("stroke"));

        vector<Point> points = parse_points(xml_elem);

        Polyline* polyline = new Polyline(fill, points);
        apply_transform(polyline, xml_elem);

        return polyline;
    }

    Line* parse_line(const XMLElement* xml_elem) {
        Color fill = parse_color(xml_elem->Attribute("stroke"));

        Point start {
            xml_elem->IntAttribute("x1"),
            xml_elem->IntAttribute("y1")
        };

        Point end {
            xml_elem->IntAttribute("x2"),
            xml_elem->IntAttribute("y2")
        };

        Line* line = new Line(fill, start, end);
        apply_transform(line, xml_elem);

        return line;
    }

    Polygon* parse_polygon(const XMLElement* xml_elem) {
        Color fill = parse_color(xml_elem->Attribute("fill"));
        vector<Point> points = parse_points(xml_elem);

        Polygon* polygon = new Polygon(fill, points);
        apply_transform(polygon, xml_elem);

        return polygon;
    }

    Rect* parse_rect(const XMLElement* xml_elem) {
        Color fill = parse_color(xml_elem->Attribute("fill"));
        // "origin" of rect
        Point top_left {
            xml_elem->IntAttribute("x"),
            xml_elem->IntAttribute("y")
        };

        int width = xml_elem->IntAttribute("width");
        int height = xml_elem->IntAttribute("height");

        Rect* rect = new Rect(fill, top_left, width, height);
        apply_transform(rect, xml_elem);

        return rect;
    }

    GroupElement* parse_group(const XMLElement* xml_elem) {
    GroupElement* group = new GroupElement();

        const XMLElement* curr = xml_elem->FirstChildElement();

        while (curr) {
            string elem_name = curr->Name();

            if (elem_name == "g") {
                // need to create a new group!
                GroupElement* nested_group = parse_group(curr);
                group->addElement(nested_group);
            } else if (elem_name == "circle") {
                Circle* circle = parse_circle(curr);
                group->addElement(circle);
            } else if (elem_name == "ellipse") {
                Ellipse* ellipse = parse_ellipse(curr);
                group->addElement(ellipse);
            } else if (elem_name == "polyline") {
                Polyline* polyline = parse_polyline(curr);
                group->addElement(polyline);
            } else if (elem_name == "line") {
                Line* line = parse_line(curr);
                group->addElement(line);
            } else if (elem_name == "polygon") {
                Polygon* polygon = parse_polygon(curr);
                group->addElement(polygon);
            } else if (elem_name == "rect") {
                Rect* rect = parse_rect(curr);
                group->addElement(rect);
            }

            curr = curr->NextSiblingElement();
        }

        apply_transform(group, xml_elem);

        return group;
    }

    void readSVG(const string& svg_file, Point& dimensions, vector<SVGElement*>& svg_elements) {
        XMLDocument doc;
        XMLError r = doc.LoadFile(svg_file.c_str());

        if (r != XML_SUCCESS) {
            throw runtime_error("Unable to load " + svg_file);
        }

        const XMLElement* xml_elem = doc.RootElement();

        dimensions.x = xml_elem->IntAttribute("width");
        dimensions.y = xml_elem->IntAttribute("height");

        // init reading
        const XMLElement* elem = xml_elem->FirstChildElement();

        while (elem) {
            const string elem_name = elem->Name();

            if (elem_name == "circle") {
                Circle* circle = parse_circle(elem);

                //! Add the circle to the vector of SVG elements
                svg_elements.push_back(circle);
            } else if (elem_name == "ellipse") {
                Ellipse* ellipse = parse_ellipse(elem);

                // Add the ellipse to the vector of SVG elements
                svg_elements.push_back(ellipse);
            } else if (elem_name == "line") {
                Line* line = parse_line(elem);

                //! Add the line to the vector of SVG elements
                svg_elements.push_back(line);
            } else if (elem_name == "polyline") {
                Polyline* polyline = parse_polyline(elem);
                //! Add the polyline to the vector of SVG elements
                svg_elements.push_back(polyline);
            } else if (elem_name == "polygon") {
                Polygon* polygon = parse_polygon(elem);

                //! Add the polygon to the vector of SVG elements
                svg_elements.push_back(polygon);
            } else if (elem_name == "rect") {
                Rect* rect = parse_rect(elem);

                //! Add the rectangle to the vector of SVG elements
                svg_elements.push_back(rect);
            } else if (elem_name == "g") {
                GroupElement* group = parse_group(elem);

                svg_elements.push_back(group);
            }

            //! Move to the next element
            elem = elem->NextSiblingElement();
        }
    }
}

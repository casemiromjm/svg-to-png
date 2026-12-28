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
                Color fill = parse_color(elem->Attribute("fill"));

                Point center {
                    elem->IntAttribute("cx"),
                    elem->IntAttribute("cy")
                };
                int r = elem->IntAttribute("r");

                Circle* circle = new Circle(fill, center, r);

                apply_transform(circle, elem);

                //! Add the circle to the vector of SVG elements
                svg_elements.push_back(circle);
            } else if (elem_name == "ellipse") {

                // center of the ellipse
                Point center {
                    elem->IntAttribute("cx"),
                    elem->IntAttribute("cy")
                };

                // ellipse radii
                Point radii {
                    elem->IntAttribute("rx"),
                    elem->IntAttribute("ry")
                };

                Color fill = parse_color(elem->Attribute("fill"));

                Ellipse* ellipse_ptr = new Ellipse(fill, center, radii);

                apply_transform(ellipse_ptr, elem);

                // Add the ellipse to the vector of SVG elements
                svg_elements.push_back(ellipse_ptr);
            } else if (elem_name == "line") {
                Color fill = parse_color(elem->Attribute("stroke"));

                Point start {
                    elem->IntAttribute("x1"),
                    elem->IntAttribute("y1")
                };

                Point end {
                    elem->IntAttribute("x2"),
                    elem->IntAttribute("y2")
                };

                Line* line = new Line(fill, start, end);

                apply_transform(line, elem);

                //! Add the line to the vector of SVG elements
                svg_elements.push_back(line);
            } else if (elem_name == "polyline") {
                Color fill = parse_color(elem->Attribute("stroke"));

                vector<Point> points = parse_points(elem);

                Polyline* polyline = new Polyline(fill, points);
                apply_transform(polyline, elem);

                //! Add the polyline to the vector of SVG elements
                svg_elements.push_back(polyline);
            } else if (elem_name == "polygon") {
                Color fill = parse_color(elem->Attribute("fill"));
                vector<Point> points = parse_points(elem);

                Polygon* polygon = new Polygon(fill, points);
                apply_transform(polygon, elem);

                //! Add the polygon to the vector of SVG elements
                svg_elements.push_back(polygon);
            } else if (elem_name == "rect") {
                Color fill = parse_color(elem->Attribute("fill"));
                // "origin" of rect
                Point top_left {
                    elem->IntAttribute("x"),
                    elem->IntAttribute("y")
                };

                int width = elem->IntAttribute("width");
                int height = elem->IntAttribute("height");

                Rect* rect = new Rect(fill, top_left, width, height);
                apply_transform(rect, elem);

                //! Add the rectangle to the vector of SVG elements
                svg_elements.push_back(rect);
            }
            // else if (strcmp(elem_name, "g") == 0) {
            //     std::vector<SVGElement*> elements;
            //     GroupElement* group = new GroupElement(elements);
            //     readGroup(elem, group);
            //     svg_elements.push_back(group);
            // }

            //! Move to the next element
            elem = elem->NextSiblingElement();
        }
    }
}

#include <sstream>
#include <stdexcept>
#include <unordered_map>
#include <vector>

#include "SVGElements.hpp"
#include "external/tinyxml2/tinyxml2.h"

using namespace std;
using namespace tinyxml2;

namespace svg {
    // internal helpers (kind of a TOC)
    using IdMap = unordered_map<string, svg::SVGElement*>;
    void apply_transform(SVGElement* element, const XMLElement* xml_elem);
    vector<Point> parse_points(const XMLElement* xml_elem);
    Ellipse* parse_ellipse(const XMLElement* xml_elem);
    Circle* parse_circle(const XMLElement* xml_elem);
    Polyline* parse_polyline(const XMLElement* xml_elem);
    Line* parse_line(const XMLElement* xml_elem);
    Polygon* parse_polygon(const XMLElement* xml_elem);
    Rect* parse_rect(const XMLElement* xml_elem);
    GroupElement* parse_group(const XMLElement* xml_elem, IdMap& id_to_elem);
    UseElement* parse_use(const XMLElement* xml_elem, const IdMap& id_to_elem);

    // Main functions

    SVGElement* parse_element(const XMLElement* xml_elem, IdMap& id_to_elem) {
        string elem_name = xml_elem->Name();

        SVGElement* svg_elem = nullptr;

        if (elem_name == "circle") {
            svg_elem = parse_circle(xml_elem);
        } else if (elem_name == "ellipse") {
            svg_elem = parse_ellipse(xml_elem);
        } else if (elem_name == "line") {
            svg_elem = parse_line(xml_elem);
        } else if (elem_name == "polyline") {
            svg_elem = parse_polyline(xml_elem);
        } else if (elem_name == "polygon") {
            svg_elem = parse_polygon(xml_elem);
        } else if (elem_name == "rect") {
            svg_elem = parse_rect(xml_elem);
        } else if (elem_name == "g") {
            svg_elem = parse_group(xml_elem, id_to_elem);
        } else if (elem_name == "use") {
            svg_elem = parse_use(xml_elem, id_to_elem);
        } else {
            // unknown tag
            // this may cause a leak if we are not in CLI (living pointers are not deleted)
            throw runtime_error("Unsupported SVG element: " + elem_name);
        }

        string id = xml_elem->Attribute("id") ? xml_elem->Attribute("id") : "";
        if (!id.empty()) {
            // sanity check if an SVG redefines an ID
            delete id_to_elem[id];

            id_to_elem[id] = svg_elem->clone();
        }

        return svg_elem;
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

        // maps an id to its SVGElement
        IdMap id_to_elem = {};

        while (elem) {

            SVGElement* svg_elem = parse_element(elem, id_to_elem);
            svg_elements.push_back(svg_elem);

            //! Move to the next element
            elem = elem->NextSiblingElement();
        }

        // delete pointers so there is no leaking
        for (auto& entry : id_to_elem) {
            delete entry.second;
        }
    }

    // Helpers definition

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

    GroupElement* parse_group(const XMLElement* xml_elem, IdMap& id_to_elem) {
        GroupElement* group = new GroupElement();

        const XMLElement* curr = xml_elem->FirstChildElement();

        while (curr) {
            SVGElement* svg_elem = parse_element(curr, id_to_elem);
            group->addElement(svg_elem);

            curr = curr->NextSiblingElement();
        }

        apply_transform(group, xml_elem);

        return group;
    }

    UseElement* parse_use(const XMLElement* xml_elem, const IdMap& id_to_elem) {
        string id = xml_elem->Attribute("href");
        id = id.substr(1);
        UseElement* use = new UseElement(id_to_elem.at(id));

        apply_transform(use, xml_elem);

        return use;
    }
}

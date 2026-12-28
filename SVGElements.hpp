//! @file SVGElements.hpp
#ifndef __svg_SVGElements_hpp__
#define __svg_SVGElements_hpp__

#include "Color.hpp"
#include "Point.hpp"
#include "PNGImage.hpp"
#include <vector>

namespace svg {

    class SVGElement {
    public:
        SVGElement();
        virtual ~SVGElement();
        // Creates a deep clone the SVGElement
        virtual SVGElement* clone() const = 0;
        virtual void draw(PNGImage& img) const = 0;
        virtual void translate(const Point& offset) = 0;
        virtual void rotate(const Point& origin, int degrees) = 0;
        virtual void scale(const Point& origin, int v) = 0;
    };

    // Declaration of namespace functions
    // readSVG -> implemented it in readSVG.cpp
    // convert -> implemented in convert.cpp

    void readSVG(const std::string& svg_file,
                 Point& dimensions,
                 std::vector<SVGElement*>& svg_elements);
    void convert(const std::string& svg_file,
                 const std::string& png_file);

    /**
     * @brief Represents an SVG ellipse with fill color, center point and x/y radii.
     */
    class Ellipse : public SVGElement {
    public:

        /**
         * @brief Initializes the Ellipse object with the specified fill color, center point, and radii along the x and y axes.
         *
         * @param fill - Color of the ellipse
         * @param center - Point where the ellipse is centered
         * @param radii -  Both the x and y radii of the ellipse
         */
        Ellipse(const Color& fill, const Point& center, const Point& radii);

        Ellipse* clone() const override;

        /**
         * @brief Draws the ellipse on a PNG image.
         *
         * @param img is the PNG image where the ellipse will be drawn
         */
        void draw(PNGImage& img) const override;

        void translate(const Point& offset) override;
        void scale(const Point& origin, int v) override;
        void rotate(const Point& origin, int degrees) override;

    private:
        //! Color of the ellipse.
        Color fill;
        //! Center of the ellipse.
        Point center;
        //! Radii of the ellipse.
        Point radii;
    };

    /**
     * @brief Represents an SVG circle with determined fill color, center point and radius.
     */
    class Circle : public Ellipse {
    public:
        /**
         * Initializes the Circle object with the specified fill color, center point, and radius.
         *
         * @param fill - The color of the circle
         * @param center - The point where the circle is centered
         * @param radius - The radius of the circle
         */
        Circle(const Color& fill, const Point& center, const int radius);
        Circle(const Circle&) = default;

        Circle* clone() const override;

        // inherits all other methods from the ellipse
    };

    /**
     * Represents an SVG polyline
     */
    class Polyline : public SVGElement {
    public:
        /**
         * Initializes the Polyline object with the specified stroke color and points.
         *
         * @param stroke - The color of the polyline
         * @param points - A vector of points that define the polyline
         */
        Polyline(const Color& stroke, const std::vector<Point>& points);

        Polyline* clone() const override;

        /**
         * Draws the polyline on a PNG image.
         *
         * @param img - The PNG image where the polyline will be draw
         */
        void draw(PNGImage& img) const override;

        void translate(const Point& offset) override;
        void scale(const Point& origin, int v) override;
        void rotate(const Point& origin, int degrees) override;

    private:
        //! Color of the polyline.
        Color stroke;
        //! Points defining the polyline.
        std::vector<Point> points;
    };

    class Line : public Polyline {
        // a polyline with only 2 points (start and end)
    public:
        /**
         * Line constructor
         *
         * @param stroke - The color of the line
         * @param start - The point where the line starts
         * @param end - The point where the line ends
         */
        Line(const Color& stroke, const Point& start, const Point& end);
        Line(const Line&) = default;

        Line* clone() const override;
    };

    class Polygon : public SVGElement {
    public:
        /**
         *
         * @param fill - The color of the polygon
         * @param points - vector of points that define the polygon
         */
        Polygon(const Color& fill, const std::vector<Point>& points);

        Polygon* clone() const override;

        void draw(PNGImage& img) const override;
        void translate(const Point& offset) override;
        void scale(const Point& origin, int v) override;
        void rotate(const Point& origin, int degrees) override;

    private:
        //! Color of the polygon.
        Color fill;
        //! Points defining the polygon.
        std::vector<Point> points;
    };

    class Rect : public Polygon {
        // a Polygon with 4 points
    public:
        /**
         * @param fill - The color of the rectangle
         * @param top_left - Top left corner point of rect (the origin)
         * @param width - rect width
         * @param height - rect height
         */
        Rect(const Color& fill,
             const Point& top_left,
             const int width,
             const int height
        );
        Rect(const Rect&) = default;

        Rect* clone() const override;
    };

    class GroupElement : public SVGElement {
    public:

        /**
         * Initializes the GroupElement object with an empty vector of SVG elements.
         */
        GroupElement();

        GroupElement* clone() const override;

        /**
         * Initializes the GroupElement object with the specified vector of SVG elements.
         *
         * @param elements - A vector of SVG elements that will be grouped together
         */
        GroupElement(const std::vector<SVGElement*>& elements);

        // copy constructor. Disabled for safety!
        GroupElement(const GroupElement&) = delete;

        /**
         * Deletes all the SVG elements in the group.
         */
        ~GroupElement();

        // assignment (copy) operator. Disabled for safety!
        GroupElement& operator=(const GroupElement&) = delete;

        void draw(PNGImage& img) const override;

        /**
         * Adds an SVG element to the group of SVG elements.
         *
         * @param element - The SVG element that will be added to the group
         */
        void addElement(SVGElement* element);

        void translate(const Point& offset) override;
        void scale(const Point& origin, int v) override;
        void rotate(const Point& origin, int degrees) override;

    private:
        //! Vector of SVG elements that are grouped together.
        std::vector<SVGElement*> elements;
    };

    class UseElement : public SVGElement {
    public:
        /*
         * Initialise UseElement. element is set to a clone of svg.
         */
        UseElement(const SVGElement* svg);
        ~UseElement();

        UseElement* clone() const override;

        // copy constructor. Disabled for safety!
        UseElement(const UseElement&) = delete;

        // assignment (copy) operator. Disabled for safety!
        UseElement& operator=(const UseElement&) = delete;

        void draw(PNGImage& img) const override;
        void translate(const Point& offset) override;
        void scale(const Point& origin, int v) override;
        void rotate(const Point& origin, int degrees) override;

    private:
        SVGElement* element;
    };

}

#endif

//! @file SVGElements.hpp
#ifndef __svg_SVGElements_hpp__
#define __svg_SVGElements_hpp__

#include "Color.hpp"
#include "Point.hpp"
#include "PNGImage.hpp"

namespace svg {

    class SVGElement {
    public:
        SVGElement();
        virtual ~SVGElement();
        virtual void draw(PNGImage& img) const = 0;
        // TODO: temporary as {} so there is no compile error, but it should be pure virtual
        virtual void translate(const Point& offset) {}
        virtual void rotate(const Point& origin, int degrees) {}
        virtual void scale(const Point& origin, int v) {}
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
    };

    class Polygon : public SVGElement {
    public:
        /**
         *
         * @param fill - The color of the polygon
         * @param points - vector of points that define the polygon
         */
        Polygon(const Color& fill, const std::vector<Point>& points);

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
    };

    /************************************************************
    * @class GroupElement
    *
    * @brief A class that represents a group of SVG elements in a SVG image. This class inherits from SVGElements and provides funcionality to define and draw a group of SVG elements.
    ************************************************************/
    class GroupElement : public SVGElement {
    public:
        /************************************************************
        * @brief Constructor for GroupElement. Initializes the GroupElement object with an empty vector of SVG elements.
        *
        ************************************************************/
        GroupElement();

        /************************************************************
        * @brief Destructor for GroupElement. Deletes all the SVG elements in the group.
        *
        ************************************************************/
        ~GroupElement() {
            for (auto element : elements) {
                delete element;
            }
        }

        /************************************************************
        * @brief Constructor for GroupElement. Initializes the GroupElement object with the specified vector of SVG elements.
        *
        * @param elements is a vector of SVG elements that will be grouped together
        ************************************************************/
        GroupElement(const std::vector<SVGElement*>& elements);

        /************************************************************
        * @brief Draws the group of SVG elements on a PNG image. This function overrides the draw method of the SVGElement class and draws the group of SVG elements on the PNG image.
        *
        * @param img is the PNG image where the group of SVG elements will be drawn
        ************************************************************/
        void draw(PNGImage& img) const override;

        /************************************************************
        * @brief Adds an SVG element to the group of SVG elements.
        *
        * @param element is the SVG element that will be added to the group
        ************************************************************/
        void addElement(SVGElement* element);

    private:
        //! Vector of SVG elements that are grouped together.
        std::vector<SVGElement*> elements;
    };

}

#endif

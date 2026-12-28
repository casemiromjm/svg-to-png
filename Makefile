# Set gcc as the C++ compiler
CXX=g++
CXXFLAGS=-std=c++11  -pedantic -Wall -Wuninitialized -Werror -g -fsanitize=address -fsanitize=undefined

HEADERS= external/tinyxml2/tinyxml2.h \
		Color.hpp \
		PNGImage.hpp \
		Point.hpp \
		SVGElements.hpp

COMMON_OBJ_FILES= external/tinyxml2/tinyxml2.o \
 				  Color.o \
				  Point.o \
				  PNGImage.o \
				  Point.o \
				  SVGElements.o \
				  readSVG.o \
				  convert.o

LIBRARY=libproj.a
PROGRAMS=svgtopng test xmldump

.PHONY: all clean test-all test-circle test-ellipse test-line test-polyline \
	test-polygon test-rect test-transforms test-group test-use test-complex

all:  $(PROGRAMS)

%.o: $(HEADERS) %.cpp
	$(CXX) $(CXXFLAGS) -c -o $*.o $*.cpp

$(LIBRARY): $(COMMON_OBJ_FILES)
	ar cr $(LIBRARY) $(COMMON_OBJ_FILES)

test: test.o $(LIBRARY)
	$(CXX) $(CXXFLAGS) -o test test.o $(LIBRARY)

xmldump: xmldump.o $(LIBRARY)
	$(CXX) $(CXXFLAGS) -o xmldump xmldump.o $(LIBRARY)

svgtopng: svgtopng.o $(LIBRARY)
	$(CXX) $(CXXFLAGS) -o svgtopng svgtopng.o $(LIBRARY)

clean:
	rm -f test_log.txt test.o xmldump.o svgtopng.o  $(COMMON_OBJ_FILES) output/* $(PROGRAMS) $(LIBRARY) delivery.zip

test-all: test
	./test

test-circle: test
	./test circle
	@echo
	./test translate_circle
	@echo
	./test rotate_circle
	@echo
	./test scale_circle

test-ellipse: test
	./test ellipse
	@echo
	./test translate_ellipse
	@echo
	./test scale_ellipse

test-line: test
	./test line
	@echo
	./test translate_line
	@echo
	./test rotate_line
	@echo
	./test scale_line

test-polyline: test
	./test polyline
	@echo
	./test translate_polyline
	@echo
	./test rotate_polyline
	@echo
	./test scale_polyline

test-polygon: test
	./test polygon
	@echo
	./test translate_polygon
	@echo
	./test rotate_polygon
	@echo
	./test scale_polygon

test-rect: test
	./test rect
	@echo
	./test translate_rect
	@echo
	./test rotate_rect
	@echo
	./test scale_rect

test-transforms: test
	./test translate
	@echo
	./test rotate
	@echo
	./test scale
	@echo
	./test transform_several

test-group: test
	./test group

test-use: test
	./test use

test-complex: test
	./test blank
	@echo
	./test batman
	@echo
	./test lion
	@echo
	./test transform_several

# useful for running a single test
run-%: test
	./test $*

delivery.zip:
	rm -f delivery.zip
	zip -9r delivery.zip README.md SVGElements.hpp SVGElements.cpp readSVG.cpp

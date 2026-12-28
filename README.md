# SVG to PNG

A simple SVG to PNG converter. Relies on _stb_ and _tinyxml2_, which are vendored in `external/`.

## Disclaimer

This project was initially developed as a uni project, but then I reworked it and extended it.

## How to run

The project uses _make_ and _g++ (C++ 11)_.

For running:

```sh
git clone git@github.com:casemiromjm/svg-to-png.git     # (or https://github.com/casemiromjm/svg-to-png.git)
cd svg-to-png
```

After that, you can use the Makefile.

```sh
make        # compile all programs (end user, test, xmldump)

./test      # run all tests. there are also recipes for running specific tests. you can check the Makefile
```

### Usage

```sh
./svgtopng <input.svg> <output.png>
```

Example:

```sh
./svgtopng input/lion.svg output/lion.png
```

## Current Supported SVG subset

### Elements

- ellipse
- circle
- polyline
- line
- polygon
- rect
- group
- use

### Transforms

- translate
- rotate
- scale
- transform-origin

### Colors

Supports named colors and colors in hex format (#rrggbb).

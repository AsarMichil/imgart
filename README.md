# imgart

A C++23 image processing library and CLI tool. Filters are composable — chain them together in a pipeline and they run in sequence.

## Filters

| Filter | What it does |
|---|---|
| `--grayscale` | Luminance-weighted grayscale |
| `--blur <radius>` | Separable box blur (two 1D passes) |
| `--edge` | Sobel edge detection |
| `--quantize <N>` | Median-cut color quantization to N colors |
| `--voronoi <N>` | Voronoi tessellation with naive, grid, or KD-tree nearest-neighbor lookup |
| `--slic <N>` | SLIC superpixel segmentation (iterative k-means in CIELAB space) |
| `--snic <N>` | SNIC superpixels (non-iterative, priority-queue based) |
| `--merge-regions` | Merge adjacent regions by LAB color distance |
| `--polygon-simplify` | Douglas-Peucker boundary simplification |
| `--morph-smooth` | Morphological smoothing via majority voting |

SLIC and SNIC both support adaptive seed placement (`--slic-adaptive`, `--snic-adaptive`) — seeds are distributed proportionally to local edge complexity so detailed areas get more superpixels.

## Usage

```
imgart input.png -o output.png --snic 400 --merge-regions 15 --polygon-simplify 1.5
```

Add `-v` for per-stage timing.

## Building

```
cmake -B build
cmake --build build
```

Requires a C++23 compiler. No external dependencies — image I/O uses [stb](https://github.com/nothings/stb) (vendored).

### Python bindings (optional)

```
cmake -B build -DBUILD_PYTHON_BINDINGS=ON
cmake --build build
```

Requires [pybind11](https://github.com/pybind/pybind11).

## Project structure

```
include/imgart/   Headers (image.h, filters.h, pipeline.h)
src/              Image class, CLI, pipeline
src/filters/      All filter implementations
third_party/stb/  stb_image, stb_image_write
```

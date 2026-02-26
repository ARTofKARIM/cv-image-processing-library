# Image Processing Library (C++)

A from-scratch image processing library in C++17 implementing convolution, Gaussian/median filtering, edge detection (Sobel, Canny), morphological operations, histogram equalization, and geometric transforms.

## Architecture
```
cv-image-processing-library/
├── include/ (image.h, filters.h, morphology.h, histogram.h, edge_detection.h, transforms.h)
├── src/ (matching .cpp implementations)
├── examples/demo.cpp
├── tests/test_filters.cpp
└── CMakeLists.txt
```
## Build
```bash
mkdir build && cd build && cmake .. && make && ./demo
```
## Technologies
- C++17, CMake, STL only (no external dependencies)










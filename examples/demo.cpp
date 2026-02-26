#include <iostream>
#include "image.h"
#include "filters.h"
#include "edge_detection.h"
#include "histogram.h"
#include "morphology.h"
#include "transforms.h"

int main() {
    Image img(100, 100, 1);
    for (int r = 20; r < 80; r++)
        for (int c = 20; c < 80; c++) img.at(r, c) = 200;
    auto blurred = Filters::gaussian_blur(img, 5, 1.0);
    auto edges = EdgeDetector::sobel(img);
    auto equalized = Histogram::equalize(img);
    auto dilated = Morphology::dilate(img, 3);
    auto resized = Transforms::resize(img, 50, 50);
    std::cout << "Original: " << img.width() << "x" << img.height() << std::endl;
    std::cout << "Resized: " << resized.width() << "x" << resized.height() << std::endl;
    std::cout << "All operations completed." << std::endl;
    return 0;
}

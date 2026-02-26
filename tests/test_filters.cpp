#include <iostream>
#include <cassert>
#include "image.h"
#include "filters.h"
#include "histogram.h"
#include "transforms.h"
#include "morphology.h"

void test_image_creation() {
    Image img(10, 10, 1);
    assert(img.width() == 10);
    assert(img.height() == 10);
    img.at(5, 5) = 128;
    assert(img.at(5, 5) == 128);
    std::cout << "PASS: test_image_creation" << std::endl;
}
void test_gaussian_blur() {
    Image img(20, 20, 1);
    img.at(10, 10) = 255;
    auto blurred = Filters::gaussian_blur(img, 3, 1.0);
    assert(blurred.at(10, 10) < 255);
    std::cout << "PASS: test_gaussian_blur" << std::endl;
}
void test_histogram() {
    Image img(10, 10, 1);
    for (int r = 0; r < 10; r++) for (int c = 0; c < 10; c++) img.at(r,c) = 100;
    auto hist = Histogram::compute(img);
    assert(hist[100] == 100);
    std::cout << "PASS: test_histogram" << std::endl;
}
void test_resize() {
    Image img(20, 20, 1);
    auto resized = Transforms::resize(img, 10, 10);
    assert(resized.width() == 10 && resized.height() == 10);
    std::cout << "PASS: test_resize" << std::endl;
}
int main() {
    test_image_creation();
    test_gaussian_blur();
    test_histogram();
    test_resize();
    std::cout << "All image processing tests passed!" << std::endl;
    return 0;
}

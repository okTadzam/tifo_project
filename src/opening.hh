#pragma once

#include <opencv4/opencv2/opencv.hpp>
#include <vector>

using namespace cv;

Mat erosion(Mat* src_image, int size);
Mat dilation(Mat* src_image, int size);
Mat closure(Mat* src_image, int size);
Mat opening(Mat* src_image, int size);
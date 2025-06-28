// Canny filter implementation from OpenCV documentation
// https://docs.opencv.org/3.4/d5/db5/tutorial_laplace_operator.html

#pragma once

#include <opencv4/opencv2/opencv.hpp>

using namespace cv;

Mat apply_laplace_filter_doc(Mat* image);

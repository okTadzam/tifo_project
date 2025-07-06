#pragma once

#include "image.hh"

#include <vector>
#include <opencv4/opencv2/opencv.hpp>

using namespace cv;

tifo::rgb24_image *get_gray_rgb(tifo::rgb24_image* rgb24_image);
tifo::rgb24_image *posterization(tifo::rgb24_image* rgb24_image);

//std::vector<tifo::rgb24_image*> separate_tones(tifo::rgb24_image* src_image);

Mat posterization(Mat* rgb_image);

std::vector<Mat> separate_tones(Mat* src_image);

Mat invert(Mat* src_image);

Mat make_it_pop(Mat* src_image);

Mat add_lines(Mat* src_image);

Mat make_halftone_image(std::vector<Mat> tones);

Mat apply_pattern(Mat src, Mat dst, Mat pattern, int length);

Mat histogram_egalisation(Mat image);
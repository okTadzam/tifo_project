#include "filter_laplace_from_opencv_doc.hh"

Mat apply_laplace_filter_doc(Mat* src_image)
{
    Mat dst;
    Mat abs_dst;

    Mat src_clone = src_image->clone();

    GaussianBlur(src_clone, src_clone, Size(3, 3), 0, 0, BORDER_DEFAULT);

    Laplacian(src_clone, dst, CV_16S, 3, 1, 0, BORDER_DEFAULT);

    convertScaleAbs(dst, abs_dst);

    return abs_dst;
}
// Sobel filter implementation from OpenCV documentation
// https://docs.opencv.org/3.4/d2/d2c/tutorial_sobel_derivatives.html

#include "filter_sobel_from_open_cv_doc.hh"

Mat apply_sobel_filter_doc(Mat* src_image)
{
    Mat grad;

    Mat grad_x;
    Mat grad_y;

    Mat abs_grad_x;
    Mat abs_grad_y;

    // Apply gaussian blur
    Mat src_clone = src_image->clone();
    //GaussianBlur(*src_image, src_clone, Size(9, 9), 0, 0, BORDER_DEFAULT);


    Sobel(src_clone, grad_x, src_image->type(), 1, 1, 3, 2, 0, BORDER_DEFAULT);
    Sobel(src_clone, grad_y, src_image->type(), 1, 1, 3, 2, 0, BORDER_DEFAULT);

    // Converting back to CV_8U
    convertScaleAbs(grad_x, abs_grad_x);
    convertScaleAbs(grad_y, abs_grad_y);

    // Gradient
    // calculate the weighted sum of two arrays
    addWeighted(abs_grad_x, 0.5, abs_grad_y, 0.5, 0, grad);

    return grad;
}

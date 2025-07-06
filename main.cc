#include "src/filter_canny_from_opencv_doc.hh"
#include "src/filter_laplace_from_opencv_doc.hh"
#include "src/filter_sobel_from_open_cv_doc.hh"
#include  "src/image_io.hh"
#include "src/modify_image.hh"
#include "src/opening.hh"
#include "src/pattern_shape_circle.hh"
#include "src/pattern_shape_square.hh"
#include "src/pattern_square_old.hh"
#include "src/pattern_cross_diag.hh"
#include "src/pattern_cross_hv.hh"
#include "src/pattern_line_vertical.hh"
#include "src/pattern_line_horizontal.hh"
#include "src/project_ui.hh"

#include <iostream>
#include <vector>
#include <opencv4/opencv2/opencv.hpp>
#include <opencv4/opencv2/highgui.hpp>

using namespace cv;

int main(int argc, char *argv[])
{
    if (argc == 2)
    {
        Mat image = cv::imread(argv[1], IMREAD_GRAYSCALE);

        image = histogram_egalisation(image);

        image = add_lines(&image);

        //image = apply_canny_filter_doc(&image);

        //image = apply_sobel_filter_doc(&image);
        //image = dilation(&image, 1);
        //image = erosion(&image, 2);

        //image = apply_laplace_filter_doc(&image);

        //VerticalLine verticalLine = VerticalLine(1, 1);
        //image = verticalLine.get_pattern(&image);

        //Circle circle = Circle(4, 4);
        //image = circle.get_pattern(&image);

        //CrossDiag crossDiag = CrossDiag(3, 5);
        //image = crossDiag.get_pattern(&image);

        imwrite("output.png", image);
    }
}

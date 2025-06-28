#include "src/filter_canny_from_opencv_doc.hh"
#include "src/filter_laplace_from_opencv_doc.hh"
#include "src/filter_sobel_from_open_cv_doc.hh"
#include  "src/image_io.hh"
#include "src/modify_image.hh"
#include "src/pattern_square.hh"

#include <iostream>
#include <opencv4/opencv2/opencv.hpp>

using namespace cv;

int main(int argc, char *argv[])
{
    if (argc == 2)
    {
        // tifo::rgb24_image *rgb24 = tifo::load_image(argv[1]);

        // rgb24 = get_gray_rgb(rgb24);
        // rgb24 = posterization(rgb24);
        // std::vector<tifo::rgb24_image*> tones = separate_tones(rgb24);
        //rgb24 = tones[0];

        // Square *square_tones = new Square(8, 1);
        // rgb24 = square_tones->get_tone(rgb24->sx, rgb24->sy);

        Mat image = cv::imread(argv[1], IMREAD_GRAYSCALE);
        // image = posterization(&image);
        std::vector<Mat> tones = separate_tones(&image);

        //Square *square_tones = new Square(8, 1);
        //image = square_tones->get_pattern(&image);

        //image = apply_sobel_filter_doc(&image);
        //image = apply_canny_filter_doc(&image);
        //image = apply_laplace_filter_doc(&image);
        //image = invert(&image);

        image = add_lines(&image);


        imwrite("output.png", image);

        // tifo::save_image(*rgb24, "output.tga");
    }
}

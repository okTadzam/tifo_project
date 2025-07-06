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

#include <iostream>
#include <vector>
#include <opencv4/opencv2/opencv.hpp>
#include <opencv4/opencv2/highgui.hpp>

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

        // Square_old *square_tones = new Square_old(8, 1);
        // rgb24 = square_tones->get_tone(rgb24->sx, rgb24->sy);

        Mat image = cv::imread(argv[1], IMREAD_GRAYSCALE);

        image = histogram_egalisation(image);

        //Image = posterization(&image);
        //Std::vector<Mat> tones = separate_tones(&image);
        ////image = tones[2];
        //Std::cout << tones.size() << "\n";

        //image = make_halftone_image(tones);

        //Square_old *square_tones = new Square_old(5, 2);
        ////image = square_tones->get_pattern(&image);
        //Mat pattern = square_tones->get_pattern(&image);

        //int length = tones[0].rows * tones[0].cols * tones[0].channels();
        //Mat image2 = Mat::zeros(image.size(), image.type());
        //for (int i = 0; i < length; i++)
        //{
        //    if (tones[0].data[i] != 255)
        //    {
        //        //std::cout << (tones[3].data[i]) << " ";
        //        image2.data[i] = pattern.data[i];
        //    }
        //    else
        //        image2.data[i] = 255;
        //}

        //image = apply_pattern(tones[2], image, square_tones->get_pattern(&image), length);
        //image = apply_canny_filter_doc(&image);
        //image = apply_laplace_filter_doc(&image);
        //image = make_it_pop(&image);
        //image = opening(&image, 1);
        //image = closure(&image, 1);
        //image = invert(&image);
        //image = erosion(&image, 1);
        //image = invert(&image);

        //image = add_lines(&image);


        //image = erosion(&image, 2);
        //image = dilation(&image, 2);
        //image = apply_canny_filter_doc(&image);

        //image = add_lines(&image);
        //image = closure(&image, 1);
        //image = opening(&image, 1);

        //image = make_halftone_image(tones);

        //Circle circle = Circle(5, 2);
        //std::vector<int> circle_pat = circle.get_tones();
        //int length = circle.ray_*2 + circle.space_ * 2;
        //std::cout << "{\n";
        //for (int y = 0; y < length; y++)
        //{
        //    std::cout << "    ";
        //    for (int x = 0; x < length; x++)
        //    {
        //        std::cout << circle_pat[x + y*length] << ", ";
        //    }
        //    std::cout << "\n";
        //}
        //std::cout << "}\n";
        //image = circle.get_pattern_inverted(&image);

        //VerticalLine verticalLine = VerticalLine(3, 5);
        //image = verticalLine.get_pattern(&image);

        //HorizontalLine horizontalLine = HorizontalLine(1, 1);
        //image = horizontalLine.get_pattern(&image);

        //CrossHV crossHv = CrossHV(1, 1);
        //image = crossHv.get_pattern(&image);

        //CrossDiag crossDiag = CrossDiag(1, 5);
        //image = crossDiag.get_pattern_inverted(&image);

        //Square square = Square(4, 10);
        //image = square.get_pattern(&image);

        image = add_lines(&image);

        //imshow("Display window", image);
        //int k = waitKey(0); // Wait for a keystroke in the window

        //if (k == 's')
        //    imwrite("output.png", image);
        imwrite("output.png", image);

        // tifo::save_image(*rgb24, "output.tga");
    }
}

#include "filter_canny_from_opencv_doc.hh"
#include "filter_laplace_from_opencv_doc.hh"
#include "modify_image.hh"
#include "opening.hh"
#include "pattern_square.hh"

#include <vector>
#include <iostream>

tifo::rgb24_image *get_gray_rgb(tifo::rgb24_image* rgb24_image)
{
    tifo::rgb24_image *image = new tifo::rgb24_image(rgb24_image->sx, rgb24_image->sy);

    for (int i = 0; i < rgb24_image->length; i += 3)
    {
        image->pixels[i] = rgb24_image->pixels[i] * 0.114
                           + rgb24_image->pixels[i+1] * 0.587
                           + rgb24_image->pixels[i+2] * 0.299;

        image->pixels[i+1] = rgb24_image->pixels[i] * 0.114
                           + rgb24_image->pixels[i+1] * 0.587
                           + rgb24_image->pixels[i+2] * 0.299;

        image->pixels[i+2] = rgb24_image->pixels[i] * 0.114
                           + rgb24_image->pixels[i+1] * 0.587
                           + rgb24_image->pixels[i+2] * 0.299;
    }

    return image;
}

tifo::rgb24_image *posterization(tifo::rgb24_image* rgb24_image)
{
    std::vector<int> values = {255, 179, 128, 45, 0};

    tifo::rgb24_image *posterized = new tifo::rgb24_image(rgb24_image->sx, rgb24_image->sy);

    for (int i = 0; i < rgb24_image->length; ++i) {
        if (rgb24_image->pixels[i] > 255.f * 0.90)
            posterized->pixels[i] = values[0];
        else if (rgb24_image->pixels[i] > values[1])
            posterized->pixels[i] = values[1];
        else if (rgb24_image->pixels[i] > values[2])
            posterized->pixels[i] = values[2];
        else if (rgb24_image->pixels[i] > values[3])
            posterized->pixels[i] = values[3];
        else
            posterized->pixels[i] = values[4];
    }

    return posterized;
}

std::vector<tifo::rgb24_image*> separate_tones(tifo::rgb24_image* rgb24_image)
{
    std::vector<tifo::rgb24_image*> tones = {};
    //std::vector<double> values = {255.0 * 0.80, 255.0 * 0.4, 0.0};
    std::vector<double> values = {179, 128, 45};

    tifo::rgb24_image *half_tone;
    for (double value : values)
    {
        half_tone = new tifo::rgb24_image(rgb24_image->sx, rgb24_image->sy);
        for(int i = 0; i < rgb24_image->length; i++)
        {
            if (rgb24_image->pixels[i] == value)
                half_tone->pixels[i] = value;
            else
                half_tone->pixels[i] = 255;

        }
        tones.push_back(half_tone);
    }

    return tones;
}

Mat posterization(Mat* rgb_image)
{
    std::vector<unsigned char> values = {255, 179, 128, 45, 0};

    // Mat posterized = rgb_image->clone();
    Mat posterized = Mat::zeros(rgb_image->size(), rgb_image->type());

    int length = rgb_image->rows * rgb_image->cols * rgb_image->channels();

    for (int i = 0; i < length; i++)
    {
        if (rgb_image->data[i] > 255.f * 0.90)
            posterized.data[i] = values[0];
        else if (rgb_image->data[i] > values[1])
            posterized.data[i] = values[1];
        else if (rgb_image->data[i] > values[2])
            posterized.data[i] = values[2];
        else if (rgb_image->data[i] > values[3])
            posterized.data[i] = values[3];
        else
            posterized.data[i] = values[4];
    }

    return posterized;
}

Mat extract_tone(Mat src, int value, int length)
{
    Mat haltfone = Mat::zeros(src.size(), src.type());;
    for (int i = 0; i < length; i++)
    {
        if (src.data[i] == value)
            haltfone.data[i] = value;
        else
            haltfone.data[i] = 255;
    }
    return haltfone;
}

std::vector<Mat> separate_tones(Mat* rgb_image)
{
    std::vector<Mat> tones = {};
    std::vector<int> values = {255, 179, 128, 45, 0};
    int length = rgb_image->rows * rgb_image->cols * rgb_image->channels();

    for (size_t j = 0; j < values.size(); j++)
    {
        tones.push_back(extract_tone(*rgb_image, values[j], length));
    }

    return tones;
}

Mat invert(Mat* src_image)
{
    Mat reversed = src_image->clone();
    int length = src_image->rows * src_image->cols * src_image->channels();

    for (int i = 0; i < length; i++)
    {
        reversed.data[i] = 255 - reversed.data[i];
    }

    return reversed;
}

//bool check_neighbours(Mat src, int ind, int length)
//{
//    int counter = 0;
//    std::vector<int> neighbours = {ind-1, ind+1};
//    //std::vector<int> neighbours = {};
//    if (ind > src.cols)
//    {
//        neighbours.push_back(ind-src.cols-1);
//        neighbours.push_back(ind-src.cols);
//        neighbours.push_back(ind-src.cols+1);
//    }
//    if (ind < length - src.cols)
//    {
//        neighbours.push_back(ind+src.cols-1);
//        neighbours.push_back(ind+src.cols);
//        neighbours.push_back(ind+src.cols+1);
//    }
//
//    for (int neighbour : neighbours)
//    {
//        if (src.data[neighbour] == 0)
//            counter += 1;
//    }
//
//    return counter > 6;
//}

Mat make_it_pop(Mat* src_image)
{
    Mat res = Mat::zeros(src_image->size(), src_image->type());
    int length = src_image->rows * src_image->cols * src_image->channels();

    for (int i = 0; i < length; i++)
    {
        if (src_image->data[i] == 0)
            res.data[i] = 255;
        else
            res.data[i] = 0;
    }

    return res;
}

Mat add_lines(Mat* src_image)
{
    Mat posterized = posterization(src_image);
    std::vector<Mat> tones = separate_tones(src_image);
    Mat res = make_halftone_image(tones);

    Mat canny = apply_canny_filter_doc(&posterized);
    Mat laplace = apply_laplace_filter_doc(&canny);
    //laplace = canny;
    laplace = closure(&laplace, 1);
    laplace = opening(&laplace, 1);
    laplace = erosion(&laplace, 1);
    laplace = make_it_pop(&laplace);

    int length = src_image->rows * src_image->cols * src_image->channels();
    for (int i = 0; i < length; i++)
    {
        if (laplace.data[i] == 0)
            res.data[i] = 0;
    }


    return res;

    //Mat res = Mat::zeros(src_image->size(), src_image->type());

    //Mat posterized = posterization(src_image);

    //Mat lines_canny = apply_canny_filter_doc(&posterized);
    //Mat lines_laplace = apply_laplace_filter_doc(&lines_canny);
    //lines_laplace = make_it_pop(&lines_laplace);
    //lines_laplace = opening(&lines_laplace, 1);
    //lines_laplace = closure(&lines_laplace, 1);

    //int length = src_image->rows * src_image->cols * src_image->channels();
    //for (int i = 0; i < length; i++)
    //{
    //    if (lines_laplace.data[i] == 0)
    //        res.data[i] = 0;
    //    else
    //        res.data[i] = posterized.data[i];
    //}

    //return res;
}

Mat add_images(Mat src_image, Mat image2)
{
    int length = src_image.rows * src_image.cols * src_image.channels();
    for (int i = 0; i < length; i++)
    {
        src_image.data[i] += image2.data[i];
    }

    return src_image;
}

Mat apply_pattern(Mat tone, Mat pattern, Mat dst, int length)
{
    for (int i = 0; i < length; i++)
    {
        if (tone.data[i] != 255)
            dst.data[i] = pattern.data[i];
    }

    return dst;
}

std::vector<Mat> make_patterns(std::vector<Mat> tones)
{
    std::vector<Mat> patterns = {};
    patterns.push_back(tones[0]);

    Square pattern_gen = Square(3, 2);
    patterns.push_back(pattern_gen.get_pattern(&tones[0]));

    pattern_gen.set_space(1);
    patterns.push_back(pattern_gen.get_pattern(&tones[0]));

    pattern_gen.set_density(8);
    patterns.push_back(pattern_gen.get_pattern(&tones[0]));

    patterns.push_back(tones[4]);

    return patterns;
}

std::vector<Mat> make_patterns_inverted(std::vector<Mat> tones)
{
    std::vector<Mat> patterns = {};
    patterns.push_back(tones[0]);

    Square pattern_gen = Square(8, 1);
    patterns.push_back(pattern_gen.get_pattern_inverted(&tones[0]));

    pattern_gen.set_density(3);
    patterns.push_back(pattern_gen.get_pattern_inverted(&tones[0]));

    pattern_gen.set_space(2);
    patterns.push_back(pattern_gen.get_pattern_inverted(&tones[0]));

    patterns.push_back(tones[4]);

    return patterns;
}

Mat make_white(Mat src, int length)
{
    Mat res = Mat::zeros(src.size(), src.type());
    for (int i= 0; i < length; i++)
        res.data[i] = 255;

    return res;
}

Mat add_pattern_to_image(Mat dst, Mat tone, Mat pattern, int length)
{
    for (int i = 0; i < length; i++)
    {
        if (tone.data[i] != 255)
            dst.data[i] = pattern.data[i];
    }
    return dst;
}

Mat add_pattern_to_image_inverted(Mat dst, Mat tone, Mat pattern, int length)
{
    for (int i = 0; i < length; i++)
    {
        if (tone.data[i] != 0)
            dst.data[i] = pattern.data[i];
    }
    return dst;
}

Mat make_halftone_image(std::vector<Mat> tones)
{
    int length = tones[0].rows * tones[0].cols * tones[0].channels();
    Mat res = make_white(tones[0], length);
    //Mat res = Mat::zeros(tones[0].size(), tones[0].type());

    std::vector<Mat> patterns = make_patterns_inverted(tones);

    for (size_t i = 0; i < tones.size(); i++)
    {
        res = add_pattern_to_image(res, tones[i], patterns[i], length);
    }

    return res;
}

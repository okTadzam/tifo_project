cmake_minimum_required(VERSION 3.21.2)

project(TP1)

set(BINARY_NAME main)

target_sources(${BINARY_NAME} PUBLIC
        image.cpp
        image_io.cpp
        modify_image.cpp
        pattern_square_old.cpp
        filter_sobel_from_open_cv_doc.cpp
        filter_canny_from_opencv_doc.cpp
        filter_laplace_from_opencv_doc.cpp
        opening.cpp
        pattern_shape_circle.cpp
        pattern_shape_square.cpp
        pattern_line_horizontal.cpp
        pattern_cross_hv.cpp
        pattern_cross_diag.cpp
        pattern_line_vertical.cpp)

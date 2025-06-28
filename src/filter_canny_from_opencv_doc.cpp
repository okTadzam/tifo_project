#include "filter_canny_from_opencv_doc.hh"

Mat apply_canny_filter_doc(Mat* src_image)
{
    Mat dst;
    Mat detected_edges;

    Mat src_clone = src_image->clone();

    blur(src_clone, detected_edges, Size(3, 3));

    Canny(detected_edges, detected_edges, 100, 100*3, 3);

    dst = Scalar::all(0);

    src_clone.copyTo(dst, detected_edges);

    return dst;
}

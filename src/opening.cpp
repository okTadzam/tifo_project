#include "opening.hh"

std::vector<unsigned char> disk1 = {
        0, 1, 0,
        1, 1, 1,
        0, 1, 0
};

std::vector<unsigned char> disk2 = {
        0, 1, 1, 1, 0,
        1, 1, 1, 1, 1,
        1, 1, 1, 1, 1,
        1, 1, 1, 1, 1,
        0, 1, 1, 1, 0
};

std::vector<unsigned char> disk3 = {
        0, 0, 1, 1, 1, 0, 0,
        0, 1, 1, 1, 1, 1, 0,
        1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1,
        0, 1, 1, 1, 1, 1, 0,
        0, 0, 1, 1, 1, 0, 0
};

std::vector<std::vector<unsigned char>> disks = {disk1, disk2, disk3};
std::vector<int> disks_length = {3, 5, 7};

Mat erosion(Mat* src_image, int size)
{
    Mat out = Mat::zeros(src_image->size(), src_image->type());

    int ind_low = size * -1;
    int ind_high = size + 1;

    unsigned char value;
    unsigned char value_to_check;
    for (int y = 0; y < src_image->rows; y++)
    {
        for (int x = 0; x < src_image->cols; x++)
        {
            value = 255;
            for (int dy = ind_low; dy < ind_high; dy++)
            {
                if (y + dy < 0 || y + dy >= src_image->rows)
                    continue;
                for (int dx = ind_low; dx < ind_high; dx++)
                {
                    if (x + dx < 0 || x + dx >= src_image->cols)
                        continue;
                    value_to_check = src_image->data[src_image->cols * (y + dy) + (x + dx)];
                    if (disks[size-1][(dx+size) + (dy + size) * disks_length[size-1]] > 0)
                        value = std::min(value, value_to_check);
                }
            }
            out.data[src_image->cols * y + x] = value;
        }
    }

    return out;
}



Mat dilation(Mat* src_image, int size)
{
    Mat out = Mat::zeros(src_image->size(), src_image->type());

    int ind_low = size * -1;
    int ind_high = size + 1;

    unsigned char value;
    unsigned char value_to_check;
    for (int y = 0; y < src_image->rows; y++)
    {
        for (int x = 0; x <  src_image->cols; x++)
        {
            value = 0;
            for (int dy = ind_low; dy < ind_high; dy++)
            {
                if (y + dy < 0 || y + dy >= src_image->rows)
                    continue;
                for (int dx = ind_low; dx < ind_high; dx++)
                {
                    if (x + dx < 0 || x + dx >= src_image->cols)
                        continue;
                    value_to_check = src_image->data[src_image->cols * (y + dy) + (x + dx)];
                    if (disks[size-1][(dx+size) + (dy + size) * disks_length[size-1]] > 0)
                        value = std::max(value, value_to_check);
                }
            }
            out.data[src_image->cols * y + x] = value;
        }
    }

    return out;
}

Mat closure(Mat* src_image, int size)
{
    Mat dil = dilation(src_image, size);

    return erosion(&dil, size);
}

Mat opening(Mat* src_image, int size)
{
    Mat eros = erosion(src_image, size);

    return dilation(&eros, size);

}

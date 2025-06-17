#include  "src/image_io.hh"
#include "src/modify_image.hh"

int main(int argc, char *argv[])
{
    if (argc == 2)
    {
        tifo::rgb24_image *rgb24 = tifo::load_image(argv[1]);
        // rgb24->rgb_to_gray();
        rgb24 = get_gray_rgb(rgb24);
        //rgb24 = posterization(rgb24);
        tifo::save_image(*rgb24, "output.tga");
    }
}

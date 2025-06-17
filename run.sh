cmake -S . -B build
cmake --build build

./build/main ../images/conv/setup_gt4.tga

magick output.tga -flip output.tga

feh output.tga
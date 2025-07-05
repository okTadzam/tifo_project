cmake -S . -B build
cmake --build build

#./build/main ../images/conv/setup_gt4.tga
#./build/main ../images/ado/Ado.tga
#./build/main ../images/ado/Ado_penlights.tga
#./build/main ../images/conv/ermite.jpg
#./build/main ../images/conv/fake_qg.tga
# ./build/main ../images/tp1/20140326_124555.tga

# magick output.tga -flip output.tga

# feh output.tga

#./build/main ../images/ado/Ado_penlights.jpg
#./build/main ../images/ado/Ado.jpg
#./build/main ../images/conv/setup_gt4.jpg;
#./build/main ../images/conv/fake_qg.jpg
#./build/main ../images/lena.png;
./build/main ../images/plop.jpg

feh output.*

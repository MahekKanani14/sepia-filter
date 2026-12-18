#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image.h"
#include "stb_image_write.h"
#include <iostream>
#include <algorithm>
#include <mdspan>

int main(){

    int x,y,n;
    unsigned char* data = stbi_load("input.jpg", &x, &y, &n, 0);

    if(data == NULL){

        std::cerr << "Allocation failed or image is corrput or invalid\n";
        std::abort();
    }

    auto md = std::mdspan(data, x, y, 3);

    for(int row = 0 ; row < x ; row++){
        for(int col = 0 ; col < y ; col++){

            int r = static_cast<int>(md[row,col,0]);
            int g = static_cast<int>(md[row,col,1]);
            int b = static_cast<int>(md[row,col,2]);

            md[row,col,0] = static_cast<unsigned char>(std::clamp(static_cast<int>(r*.393 + g*.769 + b*.189),0,255));
            md[row,col,1] = static_cast<unsigned char>(std::clamp(static_cast<int>(r*.349 + g*.686 + b*.168),0,255));
            md[row,col,2] = static_cast<unsigned char>(std::clamp(static_cast<int>(r*.272 + g*.534 + b*.131),0,255));
        }

    }

    int result = stbi_write_jpg("output.jpg", x, y, 3, data, 100);

    if(!result){
        std::cerr << "failed to generate sepia toned image\n";
    }

}
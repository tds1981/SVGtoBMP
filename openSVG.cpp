
#include <iostream>
#include "SVG.h"


int main()
{
    std::cout << "SVG Test!\n";

    SVG img1;
    img1.Open("C:/openSVG/img/cloud.svg");
    img1.SaveBmp();

    SVG img2;
    img2.Open("C:/openSVG/img/line.svg");
    img2.SaveBmp();

    SVG img3;
    img3.m( {200, 300 } , true);
    vector<float> P = {100, 100, 500, 100, 400, 300 };
    img3.C( P, { 100, 150, 255 }, 4, true);
    img3.SaveBmp("C:/openSVG/img/OUT/bez1.bmp");
    
    //img1.Open("C:/openSVG/img/croc.svg"); //ex333.svg");
    //img1.Open("C:/openSVG/img/bird1.svg");  
    //img1.Open("C:/openSVG/img/elipce.svg");
   
    
}


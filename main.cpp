#include <iostream>
#include <chrono>

#include "util/film.h"
#include "util/threadpool.h"


const int width = 1024;
const int height = 1024;
int main(){
    auto start = std::chrono::high_resolution_clock::now();

    ThreadPool threadPool(0);
    Film film(width,height);
    film.createBMPHeader(false);
    film.writeBMPHeader("Test.bmp");
    film.writeBMPImageMT(threadPool);
    //film.writeBMPImage();

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = duration_cast<std::chrono::milliseconds>(end - start).count();

    std::cout << "Execution time: " << duration << " ms\n";
    return 0;
}
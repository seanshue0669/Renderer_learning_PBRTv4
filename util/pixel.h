#ifndef COLOR_H
#define COLOR_H
#include <cstdint>

struct Pixel
{
    uint8_t r;
    uint8_t g;
    uint8_t b;

    char getr() const {return static_cast<char>(r);};
    char getg() const {return static_cast<char>(g);};
    char getb() const {return static_cast<char>(b);};
};

#endif
#ifndef FILM_H
#define FILM_H

#include <vector>
#include <fstream>
#include <stdexcept>
#include <cstring>

#include "pixel.h"
#include "threadpool.h"

//Utility Function
#pragma region Little-endian writers 
//Note: For u16,u32,i32 l-endian
static inline void write_u16_le(std::ofstream& out, uint16_t v) {
    out.put(static_cast<char>( v        & 0xFF));
    out.put(static_cast<char>((v >> 8)  & 0xFF));
}
static inline void write_u32_le(std::ofstream& out, uint32_t v) {
    out.put(static_cast<char>( v        & 0xFF));
    out.put(static_cast<char>((v >> 8)  & 0xFF));
    out.put(static_cast<char>((v >> 16) & 0xFF));
    out.put(static_cast<char>((v >> 24) & 0xFF));
}
static inline void write_i32_le(std::ofstream& out, int32_t v) {
    write_u32_le(out, static_cast<uint32_t>(v));
}
#pragma endregion

//Img format 
#pragma region FileHeader
struct FileHeader {
    uint16_t bfType;       // Mostly ('BM').
    uint32_t bfSize;       // Total file size.
    uint16_t bfReserved1;  // Just ignore it.
    uint16_t bfReserved2;  // Same~.
    uint32_t bfOffBits;    // Usally 54(14 (File Header) + 40 (DIB Header)).
    
    void init(uint32_t fileSize, uint32_t offBits) {
        bfType      = 0x4D42; // 'BM'
        bfSize      = fileSize;
        bfReserved1 = 0;
        bfReserved2 = 0;
        bfOffBits   = offBits;
    }
    void write(std::ofstream& out){
        write_u16_le(out, bfType       );
        write_u32_le(out, bfSize       );
        write_u16_le(out, bfReserved1  );
        write_u16_le(out, bfReserved2  );
        write_u32_le(out, bfOffBits    );
    }
};
#pragma endregion

#pragma region DIBHeader
struct DIBHeader {
    uint32_t biSize;          // DIBHeader size.
    int32_t  biWidth;         // Image width.
    int32_t  biHeight;        // Image height.
    uint16_t biPlanes;        // Alaways be one!!
    uint16_t biBitCount;      // In this case 24Bit (R8 G8 B8).
    uint32_t biCompression;   // ENUM for compress parameter,mostly 0 (BI_RGB).
    uint32_t biSizeImage;     // Image RGB size + padding.
    int32_t  biXPelsPerMeter; // DPI set to 0.
    int32_t  biYPelsPerMeter; // DPI set to 0.
    uint32_t biClrUsed;       // Mostly be 0.
    uint32_t biClrImportant;  // Mostly be 0.

    void init (int32_t w, int32_t h, uint32_t imageSize, bool topDown) {
        biSize          = 40;
        biWidth         = w;
        biHeight        = topDown ? -h : h; // negative for top-down
        biPlanes        = 1;
        biBitCount      = 24;
        biCompression   = 0; // BI_RGB
        biSizeImage     = imageSize;
        biXPelsPerMeter = 0;
        biYPelsPerMeter = 0;
        biClrUsed       = 0;
        biClrImportant  = 0;
    }
    void write(std::ofstream& out){
        // DIB header
        write_u32_le(out, biSize         );
        write_i32_le(out, biWidth        );
        write_i32_le(out, biHeight       );
        write_u16_le(out, biPlanes       );
        write_u16_le(out, biBitCount     );
        write_u32_le(out, biCompression  );
        write_u32_le(out, biSizeImage    );
        write_i32_le(out, biXPelsPerMeter);
        write_i32_le(out, biYPelsPerMeter);
        write_u32_le(out, biClrUsed      );
        write_u32_le(out, biClrImportant );
    }
};
#pragma endregion

//Film property
using rowStride_data = std::vector<Pixel>;

class Film {
public:
    //Note: Constructor
    Film(int width, int height);

    int  width () const { return m_width ; }
    int  height() const { return m_height; }

    //Note: Set/Get pixel at (x,y), where y=0 is top row in memory
    void setPixel        (int x, int y, const Pixel& p);
    const Pixel& getPixel(int x, int y) const;

    
    void createBMPHeader   (bool topDown = false);
    //Note: Write BMP (24-bit)
    bool writeBMPHeader    (const std::string& p_filename);
    bool writeBMPImage     ();
    void writeBMPImageByRow(size_t p_targetRow);   
    bool writeBMPImageMT   (ThreadPool& p_threadPool);

private:
    //Note: IMG data
    FileHeader fHeader;
    DIBHeader  dHeader;
    std::vector<rowStride_data> BMP_img; // rows[y][x]
    
    //Note: IMG temporary data
    std::vector<char> pad;
    std::streamsize   m_paddingBytes;
    bool isPadding = false;
    bool isTopDown = false;

    //Note: IMG attribute
    int m_width;
    int m_height;

    //Note: BMP file writer
    std::ofstream out;

    //Note: Bounds check helper
    static void assertInBounds(int x, int y, int w, int h);
};
#endif
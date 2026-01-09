#include "film.h"

Film::Film(int width, int height)
    : m_width(width), m_height(height), BMP_img(height, rowStride_data(width, Pixel{0,0,0})) {
    if (width <= 0 || height <= 0) {
        throw std::invalid_argument("Film: width/height must be positive");
    }
}

void Film::assertInBounds(int x, int y, int w, int h) {
    if (x < 0 || x >= w || y < 0 || y >= h) {
        throw std::out_of_range("Pixel coordinates out of bounds");
    }
}

void Film::setPixel(int x, int y, const Pixel& p) {
    assertInBounds(x, y, m_width, m_height);
    BMP_img[y][x] = p; // y=0 is top in memory
}

const Pixel& Film::getPixel(int x, int y) const {
    assertInBounds(x, y, m_width, m_height);
    return BMP_img[y][x];
}

void Film::createBMPHeader(bool topDown) {
    uint32_t rowSize       = ((m_width * 3u + 3u) / 4u) * 4u;
    uint32_t paddingBytes  = rowSize - m_width * 3u;
    uint32_t pixelDataSize = rowSize * static_cast<uint32_t>(m_height);
    uint32_t fileHeaderSz  = 14u;
    uint32_t dibHeaderSz   = 40u;
    uint32_t offBits       = fileHeaderSz + dibHeaderSz;
    uint32_t fileSize      = offBits + pixelDataSize;

    fHeader.init(fileSize, offBits);
    dHeader.init(m_width, m_height, pixelDataSize, topDown);
    pad.resize(static_cast<int>(paddingBytes), 0);

    m_paddingBytes = static_cast<std::streamsize>(paddingBytes);
    isTopDown =  topDown;
}

bool Film::writeBMPHeader(const std::string& p_filename){
    out.open(p_filename, std::ios::binary);
    if (!out) return false;

    fHeader.write(out);
    dHeader.write(out);
    return static_cast<bool>(out);
}

bool Film::writeBMPImage(){
    if (!out) return false;

    int start = isTopDown ? 0 : (m_height - 1);
    int step  = isTopDown ? 1 : -1;

    for (int y = 0, h = start; y < m_height; ++y, h += step) {
        writeBMPImageByRow(static_cast<size_t>(h));
    }
    return static_cast<bool>(out);
}

void Film::writeBMPImageByRow(size_t p_targetRow){
    const auto& row = BMP_img[p_targetRow];
    for (int x = 0; x < m_width; ++x) {
        const Pixel& p = row[x];
        out.put(p.getb());
        out.put(p.getg());
        out.put(p.getr());
    }
    if (isPadding) out.write(pad.data(), m_paddingBytes);
}

//TODO: Understand this shit :(
bool Film::writeBMPImageMT(ThreadPool& p_threadPool) {
    if (!out) return false;

    const uint32_t RS  = ((static_cast<uint32_t>(m_width) * 3u + 3u) / 4u) * 4u; // rowSize
    const uint32_t PAD = RS - static_cast<uint32_t>(m_width) * 3u;               // paddingBytes
    const uint32_t pixelDataSize = RS * static_cast<uint32_t>(m_height);

    std::vector<char> buffer(pixelDataSize, 0);
    char* const base = buffer.data();

    const int H = m_height;
    const int W = m_width;

    const int start = isTopDown ? 0 : (H - 1);
    const int step  = isTopDown ? 1 : -1;

    std::vector<std::future<void>> futs;
    futs.reserve(static_cast<size_t>(H));
    #pragma region Task
    auto encode_row = [this, W, RS, PAD, base](int fileY, int srcY) {
        const auto& r = BMP_img[static_cast<size_t>(srcY)];
        char* dst = base + static_cast<size_t>(fileY) * RS;

        for (int x = 0; x < W; ++x) {
            const Pixel& p = r[static_cast<size_t>(x)];
            *dst++ = static_cast<char>(p.b);
            *dst++ = static_cast<char>(p.g);
            *dst++ = static_cast<char>(p.r);
        }
        if (PAD) {
            std::memset(dst, 0, static_cast<size_t>(PAD));
        }
    };
    #pragma endregion
    
    for (int fileY = 0, srcY = start; fileY < H; ++fileY, srcY += step) {
        futs.emplace_back(p_threadPool.submit([=] { encode_row(fileY, srcY); }));
    }

    for (auto& f : futs) f.get();

    out.write(buffer.data(), static_cast<std::streamsize>(buffer.size()));
    
    return static_cast<bool>(out);
}


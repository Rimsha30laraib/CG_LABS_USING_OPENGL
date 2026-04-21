#ifndef PIXMAP_H
#define PIXMAP_H

#include <cmath>
#include <cstdio>
#include <cassert>
#include <string>
#include <GL/gl.h>

typedef unsigned char uchar;

class mRGBA {
public:
    unsigned char r, g, b, a;

    mRGBA() : r(0), g(0), b(0), a(255) {}
    mRGBA(const mRGBA &p) : r(p.r), g(p.g), b(p.b), a(p.a) {}
    mRGBA(unsigned char rr, unsigned char gg, unsigned char bb, unsigned char aa)
        : r(rr), g(gg), b(bb), a(aa) {}

    void set(unsigned char rr, unsigned char gg, unsigned char bb, unsigned char aa) {
        r = rr; g = gg; b = bb; a = aa;
    }
};

class RGBApixmap {
private:
    mRGBA *pixel;  // array of pixels

public:
    int nRows, nCols; // dimensions of pixel map

    RGBApixmap() : nRows(0), nCols(0), pixel(nullptr) {}
    
    RGBApixmap(int rows, int cols) 
        : nRows(rows), nCols(cols), pixel(new mRGBA[rows * cols]) {}

    ~RGBApixmap() { freeIt(); }

    void freeIt() {
        delete[] pixel;
        pixel = nullptr;
        nRows = nCols = 0;
    }

    void mDraw() {
        
        if (nRows == 0 || nCols == 0 || !pixel)
            return;

        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glDrawPixels(nCols, nRows, GL_RGBA, GL_UNSIGNED_BYTE, pixel);
    }

    int mRead(int x, int y, int wid, int ht) {
        freeIt();
        nRows = ht;
        nCols = wid;
        pixel = new mRGBA[nRows * nCols];
        if (!pixel) return -1;

        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glReadPixels(x, y, nCols, nRows, GL_RGBA, GL_UNSIGNED_BYTE, pixel);
        return 0;
    }

    void setPixel(int x, int y, mRGBA color) {
        if (x >= 0 && x < nCols && y >= 0 && y < nRows)
            pixel[nCols * y + x] = color;
    }

    mRGBA getPixel(int x, int y) const {
        assert(x >= 0 && x < nCols);
        assert(y >= 0 && y < nRows);
        return pixel[nCols * y + x];
    }

    int readBMPFile(const std::string& fname, float para);

    void setChromaKey(int r, int g, int b);

    RGBApixmap& rotateImage(void);

    int writeBMPFile(const std::string& fname) const;
};

unsigned short getShort(FILE *fp) {
    unsigned char bytes[2];
    fread(bytes, 1, 2, fp);
    return (bytes[1] << 8) | bytes[0];
}

unsigned long getLong(FILE *fp) {
    unsigned char bytes[4];
    fread(bytes, 1, 4, fp);
    return (bytes[3] << 24) | (bytes[2] << 16) | (bytes[1] << 8) | bytes[0];
}

void fskip(FILE *fp, int num_bytes) {
    fseek(fp, num_bytes, SEEK_CUR);
}

float fx(float x, float a0, float a1) {
    float t = x / a1;
    return a0 * exp(-t * t);
}

int getAlpha(int row, int col, int nRows, int nCols, float (*p)(float, float, float), float a1) {
    float rowCenter = nRows / 2.0;
    float colCenter = nCols / 2.0;
    float dx = row - rowCenter;
    float dy = col - colCenter;
    float dist = sqrt(dx * dx + dy * dy);
    return static_cast<int>((*p)(dist, 255.0, a1));
}

int RGBApixmap::readBMPFile(const std::string& fname, float para) {
    FILE *fp = fopen(fname.c_str(), "rb");
    if (!fp) {
        printf("Error opening file %s.\n", fname.c_str());
        return 0;
    }
 else {
    printf("Successfully opened file: %s\n", fname.c_str());
}

    if (fgetc(fp) != 'B' || fgetc(fp) != 'M') {
        fclose(fp);
        printf("%s is not a bitmap file.\n", fname.c_str());
        return 0;
    }

    unsigned long fileSize = getLong(fp);
    getShort(fp); // reserved1
    getShort(fp); // reserved2
    unsigned long offBits = getLong(fp);
    unsigned long headerSize = getLong(fp);
    unsigned long numCols = getLong(fp);
    unsigned long numRows = getLong(fp);
    getShort(fp); // planes
    unsigned short bitsPerPixel = getShort(fp);
    getLong(fp); // compression
    getLong(fp); // imageSize
    getLong(fp); // xPels
    getLong(fp); // yPels
    getLong(fp); // numLUTentries
    getLong(fp); // impColors

    if (bitsPerPixel != 24) {
        printf("Error: bitsPerPixel is not 24\n");
        fclose(fp);
        return 0;
    }

    int nBytesInRow = ((3 * numCols + 3) / 4) * 4;
    int numPadBytes = nBytesInRow - 3 * numCols;

    freeIt();
    nRows = numRows;
    nCols = numCols;
    pixel = new mRGBA[nRows * nCols];
    if (!pixel) {
        fclose(fp);
        return 0;
    }

    for (int row = 0; row < numRows; ++row) {
        for (int col = 0; col < numCols; ++col) {
            int b = fgetc(fp);
            int g = fgetc(fp);
            int r = fgetc(fp);
            int count = row * numCols + col;
            if (bitsPerPixel == 24) {
                pixel[count] = mRGBA(static_cast<uchar>(r), static_cast<uchar>(g), static_cast<uchar>(b), 255);
            }
        }
        fskip(fp, numPadBytes);
    }

    fclose(fp);
    return 1;
}

void RGBApixmap::setChromaKey(int r, int g, int b) {
    for (int row = 0; row < nRows; ++row) {
        for (int col = 0; col < nCols; ++col) {
            int index = row * nCols + col;
            if (pixel[index].r == r && pixel[index].g == g && pixel[index].b == b) {
                pixel[index].a = 0;
            } else {
                pixel[index].a = 255;
            }
        }
    }
}

RGBApixmap& RGBApixmap::rotateImage(void) {
    // Placeholder for image rotation implementation
    return *this;
}

int RGBApixmap::writeBMPFile(const std::string& fname) const {
    FILE *fp = fopen(fname.c_str(), "wb");
    if (!fp) {
        printf("Error opening file %s.\n", fname.c_str());
        return 0;
    }

    // Write BMP header and data here

    fclose(fp);
    return 1;
}

#endif // PIXMAP_H

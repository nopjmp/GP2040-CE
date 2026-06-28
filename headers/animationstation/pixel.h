#ifndef PIXEL_HPP_
#define PIXEL_HPP_

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <vector>

struct Pixel {
  Pixel(int index, uint32_t mask = 0) : index(index), mask(mask) { }
  Pixel(int index, std::vector<uint8_t> positions) : index(index), positions(positions) { }
  Pixel(int index, uint32_t mask, std::vector<uint8_t> positions) : index(index), mask(mask), positions(positions) { }
  Pixel(int index, uint32_t mask, uint32_t gpioMask, std::vector<uint8_t> positions) : index(index), mask(mask), gpioMask(gpioMask), positions(positions) { }

  int index;                      // The pixel index
  uint32_t mask;                  // Used to detect per-pixel lighting
  uint32_t gpioMask {0};          // Used to detect per-pixel lighting for physical pin layouts
  std::vector<uint8_t> positions; // The actual LED indexes on the chain
};

inline const Pixel NO_PIXEL(-1);

struct PixelMatrix {
  PixelMatrix() { }

  std::vector<std::vector<Pixel>> pixels;
  uint8_t ledsPerPixel;
  void setup(std::vector<std::vector<Pixel>> pixels, int ledsPerPixel = -1) {
    this->pixels = pixels;
    this->ledsPerPixel = ledsPerPixel;
  }

  inline int getLedCount() {
    int count = 0;
    for (auto &col : pixels)
      for (auto &pixel : col)
        if (pixel.index == NO_PIXEL.index)
          continue;
        else
          for (auto &position : pixel.positions)
            if (position >= count)
              count = position + 1;

    return count;
  }

  inline uint16_t getPixelCount() const {
    uint16_t count = 0;
    for (auto &col : pixels)
      count += col.size();

    return count;
  }

};

inline bool operator==(const Pixel &lhs, const Pixel &rhs) {
  return lhs.index == rhs.index;
}

#endif

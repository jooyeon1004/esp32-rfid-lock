#pragma once
struct SpiStub {
  bool correct = false;
  void begin(int sck, int miso, int mosi, int ss) {
    correct = sck == 18 && miso == 19 && mosi == 23 && ss == 5;
  }
};
static SpiStub SPI;

// Desktop-only test harness. The test fixture never goes into the Arduino build.
#include "../esp32-rfid-lock/esp32-rfid-lock.ino"
#define CHECK(expr) do { if (!(expr)) return __LINE__; } while (0)
int main() {
  setup();
  CHECK(outputPin == 13 && level == LOW && activations == 0 && SPI.correct);
  loop();
  CHECK(activations == 0);
  reader.present = true;
  reader.readable = false;
  loop();
  CHECK(activations == 0);
  reader.readable = true;
  reader.uid.uidByte[0] = 99;
  loop();
  CHECK(level == LOW && activations == 0);
  for (int i=0; i<2; ++i) {
    reader.version = i == 0 ? 0x00 : 0xFF;
    int before = reader.initCount;
    loop();
    CHECK(level == LOW && activations == 0 && reader.initCount == before+1);
  }
  reader.version = 0x92;
  reader.present = true;
  for (int i=0; i<4; ++i) reader.uid.uidByte[i] = (byte)(i+1);
  reader.uid.size = 7;
  loop();
  CHECK(activations == 0);
  reader.uid.size = 4;
  reader.present = true;
  int before = reader.initCount;
  loop();
#ifdef TEST_ENROLLED
  CHECK(activations == 1 && level == LOW);
  CHECK(lastOff - lastOn == 1500 && reader.lastInit - lastOff == 200);
  CHECK(reader.initCount == before+1);
  reader.uid.uidByte[3] = 5;
  reader.present = true;
  loop();
  CHECK(activations == 1 && level == LOW);
#else
  CHECK(activations == 0 && level == LOW && reader.initCount == before);
#endif
  return 0;
}

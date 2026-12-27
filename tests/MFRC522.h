#pragma once
#include "Arduino.h"
struct MFRC522 {
  enum { VersionReg = 0x37 << 1 };
  struct { byte uidByte[10] = {}; byte size = 4; } uid;
  int initCount = 0;
  unsigned long lastInit = 0;
  bool present = false, readable = true;
  byte version = 0x92;
  MFRC522(byte, byte) {}
  void PCD_Init() { ++initCount; lastInit = nowMs; }
  byte PCD_ReadRegister(int) const { return version; }
  bool PICC_IsNewCardPresent() const { return present; }
  bool PICC_ReadCardSerial() const { return readable; }
  void PICC_HaltA() { present = false; }
  void PCD_StopCrypto1() {}
};

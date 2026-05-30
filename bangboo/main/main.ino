// ==========================================
// FILE: main.ino (KODE FINAL - CUSTOM WARNA)
// ==========================================

#include <Arduino_GFX_Library.h>
#include <Adafruit_GFX.h>
#include "animation.h" 

// Pengaturan Hardware Layar
Arduino_DataBus *bus = new Arduino_HWSPI(2 /* DC */, -1 /* CS */, 4 /* SCK */, 6 /* MOSI */);
Arduino_GFX *gfx = new Arduino_ST7789(bus, 3 /* RST */, 0 /* rotation */, true /* IPS */, 240 /* width */, 240 /* height */); 

// Canvas internal untuk Double Buffering (Anti-Tearing)
Arduino_GFX *canvas = new Arduino_Canvas(240, 240, gfx);

#ifndef BLACK
#define BLACK   0x0000
#endif

// Konfigurasi ukuran data asli (128x64) dan skala 2x
const int lebarAsli = 128;   
const int tinggiAsli = 64;  
const int skala = 2; 

// Posisi tengah otomatis
const int offsetX = (240 - (lebarAsli * skala)) / 2;  
const int offsetY = (240 - (tinggiAsli * skala)) / 2; 

// --- Prototipe Fungsi (Sekarang menerima parameter warnaMata di paling ujung) ---
void playEkspresi(const uint8_t** animasi, int totalFrames, int frameDelay, int loopCount, uint16_t warnaMata);

// Variabel Kontrol Trigger Ekspresi
int currentTrigger = 0; 

void setup() {
  Serial.begin(115200);
  gfx->begin();
  gfx->fillScreen(BLACK);
  gfx->setRotation(0); 

  canvas->begin();
  Serial.println("Bangboo Ready...");
}

void loop() {
  // Cek input dari Serial Monitor
  if (Serial.available() > 0) {
    char pemicu = Serial.read();
    if (pemicu == '1') currentTrigger = 1; 
    if (pemicu == '2') currentTrigger = 2; 
    if (pemicu == '3') currentTrigger = 3; 
    if (pemicu == '4') currentTrigger = 4; 
  }

  // --- DI SINI TEMPAT TARUH HEX WARNANYA (Parameter Paling Kanan) ---
  if (currentTrigger == 1) {
    playEkspresi((const uint8_t**)ekspresi_senang, 21, 45, 1, 0x07E0); // 0xFFE0 = Kuning Bangboo
    currentTrigger = 0; 
  } 
  else if (currentTrigger == 2) {
    playEkspresi((const uint8_t**)ekspresi_sedih, 21, 50, 1, 0x07E0);  // 0x001F = Biru Sedih
    currentTrigger = 0;
  } 
  else if (currentTrigger == 3) {
    playEkspresi((const uint8_t**)ekspresi_marah, 21, 50, 1, 0x07E0);  // 0xF800 = Merah Marah 
    currentTrigger = 0;
  } 
  else if (currentTrigger == 4) {
    playEkspresi((const uint8_t**)ekspresi_kaget, 29, 25, 1, 0x07E0);  // 0x07FF = Cyan Kaget
    currentTrigger = 0;
  } 
  else {
    // Idle Kedip juga kita kasih warna Kuning biar seragam
    playEkspresi((const uint8_t**)ekspresi_kedip, 25, 30, 1, 0x07E0);  
  }
}

// =========================================================================
// FUNGSI MASTER RENDER
// =========================================================================
void playEkspresi(const uint8_t** animasi, int totalFrames, int frameDelay, int loopCount, uint16_t warnaMata) {
  for (int l = 0; l < loopCount; l++) {
    for (int i = 0; i < totalFrames; i++) {
      
      canvas->fillScreen(BLACK);
      
      for (int y = 0; y < tinggiAsli; y++) {
        for (int x = 0; x < lebarAsli; x++) {
          
          int byteIdx = (y * lebarAsli + x) / 8;
          int bitIdx = 7 - ((y * lebarAsli + x) % 8);
          
          bool pixel = pgm_read_byte(&(animasi[i][byteIdx])) & (1 << bitIdx);
          
          // KODE WARNA UTAMANYA DIEKSEKUSI DI SINI SECARA OTOMATIS
          uint16_t warna = pixel ? warnaMata : BLACK;
          
          int screenX = offsetX + (x * skala);
          int screenY = offsetY + (y * skala);
          
          canvas->writePixel(screenX,     screenY,     warna);
          canvas->writePixel(screenX + 1, screenY,     warna);
          canvas->writePixel(screenX,     screenY + 1, warna);
          canvas->writePixel(screenX + 1, screenY + 1, warna);
        }
      }
      canvas->flush();
      delay(frameDelay);
    }
  }
}
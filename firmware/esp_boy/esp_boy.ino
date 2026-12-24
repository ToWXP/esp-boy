/*
 * ESP Boy - handheld Game Boy (DMG) emulator for ESP32 + ST7735S
 * https://github.com/ToWXP/esp-boy
 *
 * Emulator core: Peanut-GB by Mahyar Koshkouei (deltabeard), MIT - download peanut_gb.h from
 *   https://github.com/deltabeard/Peanut-GB  into this sketch folder.
 * ROMs are NOT included. Dump your own cartridges (see docs/ROMS_AND_LEGAL.md).
 *
 * Pins (ESP32-32D N4)            Normal rotation   (180 deg swaps pairs, see applyFlip)
 *   TFT SCL/SDA/CS/DC/RST   18 / 23 / 5 / 21 / 22
 *   SD  CS / MISO (shared SCK+MOSI)  4 / 19
 *   Up 26  Down 33  Left 25  Right 32  A 12  B 13  Start 27  Select 14
 *   (buttons wired GPIO -> GND, INPUT_PULLUP)
 *
 * Controls
 *   Menu : D-pad = move, A or Start = play, Select = change palette
 *   Game : Start + Select = pause menu (resume / save / palette / screen / rotation / exit)
 *
 * SD card layout (FAT32)
 *   /Name.gb            games (max 60, file name < 32 chars)
 *   /saves/Name.sav     created automatically
 *   /covers/Name.bmp    optional 24-bit BMP, max 44x40 px
 */
#include <SD.h>
#include <TFT_eSPI.h>
#include <Preferences.h>
#include "esp_partition.h"
#define ENABLE_SOUND 0
#define ENABLE_LCD 1
#include "peanut_gb.h"

TFT_eSPI tft;
TFT_eSprite tile = TFT_eSprite(&tft);
Preferences prefs;
static struct gb_s gb;
static const uint8_t *rom = nullptr;
static uint8_t cram[32768];
static uint16_t fb[160 * 128];
static uint16_t pal[4];

static const esp_partition_t *romPart = nullptr;
static esp_partition_mmap_handle_t romHandle;
static bool mapped = false;

// ---- palettes (light -> dark) ----
const int NPAL = 6;
const char *PAL_NAMES[NPAL] = {"Green", "Gray", "Amber", "Blue", "Red", "Sepia"};
const uint8_t PALS[NPAL][4][3] = {
  {{155,188,15},{139,172,15},{48,98,48},{15,56,15}},
  {{255,255,255},{170,170,170},{85,85,85},{0,0,0}},
  {{255,230,150},{220,160,60},{130,80,20},{30,15,0}},
  {{224,248,255},{120,180,230},{40,80,160},{0,16,48}},
  {{255,225,225},{235,130,130},{150,50,60},{40,0,10}},
  {{240,225,190},{190,160,110},{110,80,50},{40,25,15}}
};
int palIdx = 0;
void applyPalette() {
  for (int i = 0; i < 4; i++) pal[i] = tft.color565(PALS[palIdx][i][0], PALS[palIdx][i][1], PALS[palIdx][i][2]);
}
void nextPalette() {
  palIdx = (palIdx + 1) % NPAL;
  applyPalette();
  prefs.putUChar("pal", palIdx);
}

// ---- buttons ----
int pinU = 26, pinD = 33, pinL = 25, pinR = 32, pinA = 12, pinB = 13, pinS = 27, pinSel = 14;
const int allPins[] = {26, 33, 25, 32, 12, 13, 27, 14};

// ---- 180 degree rotation (screen + buttons) ----
bool flipped = false;
void applyFlip() {
  tft.setRotation(flipped ? 1 : 3);
  if (flipped) { pinU = 33; pinD = 26; pinL = 32; pinR = 25; pinA = 13; pinB = 12; pinS = 14; pinSel = 27; }
  else         { pinU = 26; pinD = 33; pinL = 25; pinR = 32; pinA = 12; pinB = 13; pinS = 27; pinSel = 14; }
}
bool pressed(int p) { return !digitalRead(p); }
bool anyPressed() { for (int p : allPins) if (pressed(p)) return true; return false; }
void waitRelease() { while (anyPressed()) delay(10); delay(30); }

// ---- saves ----
static size_t saveSize = 0;
static bool dirty = false;
static uint32_t lastWrite = 0;
int cur = 0;

uint8_t rom_read(struct gb_s *, const uint_fast32_t a) { return rom[a]; }
uint8_t cram_read(struct gb_s *, const uint_fast32_t a) { return cram[a]; }
void cram_write(struct gb_s *, const uint_fast32_t a, const uint8_t v) {
  if (cram[a] != v) { cram[a] = v; dirty = true; lastWrite = millis(); }
}
void gb_err(struct gb_s *, const enum gb_error_e e, const uint16_t v) { Serial.printf("GB error %d\n", e); }

// ---- screen mode ----
const int NVIEW = 4;
const char *VIEW_NAMES[NVIEW] = {"Top", "Center", "Bottom", "Full"};
int viewIdx = 1;

void draw_line(struct gb_s *, const uint8_t px[160], const uint_fast8_t line) {
  int y;
  bool mix = false;
  if (viewIdx == 3) {                       // Full: 144 -> 128 scaled
    y = line * 8 / 9;
    mix = line && y == (line - 1) * 8 / 9;
  } else {                                  // 1:1 crop, offset 0/8/16
    y = line - viewIdx * 8;
    if (y < 0 || y >= 128) return;
  }
  uint16_t *d = &fb[y * 160];
  for (int x = 0; x < 160; x++) {
    uint16_t c = pal[px[x] & 3];
    d[x] = mix ? ((d[x] & 0xF7DE) >> 1) + ((c & 0xF7DE) >> 1) : c;
  }
}

// ---- game list ----
#define MAXG 60
char names[MAXG][32];
bool hasSave[MAXG];
bool hasCover[MAXG];
int count = 0;

String baseName(const char *n) { String s = n; return s.substring(0, s.length() - 3); }
String savePath(const char *n) { return "/saves/" + baseName(n) + ".sav"; }
String coverPath(const char *n) { return "/covers/" + baseName(n) + ".bmp"; }

void listGames() {
  File root = SD.open("/");
  File f = root.openNextFile();
  while (f && count < MAXG) {
    String n = f.name();
    String l = n; l.toLowerCase();
    if (!f.isDirectory() && !n.startsWith(".") && l.endsWith(".gb") && n.length() < 32) strcpy(names[count++], n.c_str());
    f = root.openNextFile();
  }
  root.close();
  for (int i = 0; i < count - 1; i++)
    for (int j = 0; j < count - 1 - i; j++)
      if (strcasecmp(names[j], names[j + 1]) > 0) {
        char t[32]; strcpy(t, names[j]); strcpy(names[j], names[j + 1]); strcpy(names[j + 1], t);
      }
  for (int i = 0; i < count; i++) {
    hasSave[i] = SD.exists(savePath(names[i]));
    hasCover[i] = SD.exists(coverPath(names[i]));
  }
}

void saveGame(bool force) {
  if (!saveSize || (!dirty && !force)) return;
  File f = SD.open(savePath(names[cur]), FILE_WRITE);
  if (f) { f.write(cram, saveSize); f.close(); hasSave[cur] = true; }
  dirty = false;
}

// ---- UI ----
void msg(const char *m, uint16_t c = TFT_RED) {
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(c, TFT_BLACK);
  tft.drawString(m, 4, 56, 2);
  delay(1500);
}
void fail(const char *m) { msg(m); while (1) delay(1000); }

// ---- main menu (grid) ----
const int TW = 48, TH = 44;  // card size (44x40 inner area for the cover)

uint16_t rd16(File &f) { uint16_t v = 0; f.read((uint8_t *)&v, 2); return v; }
uint32_t rd32(File &f) { uint32_t v = 0; f.read((uint8_t *)&v, 4); return v; }

// 24-bit BMP cover, max 44x40, automatically mapped to the 4 palette shades
bool drawCover(int idx) {
  File f = SD.open(coverPath(names[idx]));
  if (!f) return false;
  if (rd16(f) != 0x4D42) { f.close(); return false; }
  f.seek(10); uint32_t off = rd32(f);
  f.seek(18); int32_t w = (int32_t)rd32(f); int32_t h = (int32_t)rd32(f);
  f.seek(28); uint16_t bpp = rd16(f);
  bool bottomUp = h > 0;
  if (h < 0) h = -h;
  if (bpp != 24 || w <= 0 || w > 44 || h == 0 || h > 40) { f.close(); return false; }
  uint32_t rowSize = (w * 3 + 3) & ~3;
  static uint8_t row[136];
  int ox = 2 + (44 - w) / 2, oy = 2 + (40 - h) / 2;
  for (int r = 0; r < h; r++) {
    f.seek(off + r * rowSize);
    f.read(row, rowSize);
    int yy = oy + (bottomUp ? h - 1 - r : r);
    for (int c = 0; c < w; c++) {
      int l = (row[c * 3 + 2] * 77 + row[c * 3 + 1] * 150 + row[c * 3] * 29) >> 8;
      tile.drawPixel(ox + c, yy, pal[3 - (l >> 6)]);
    }
  }
  f.close();
  return true;
}

// Generated card when no cover exists: dotted pattern, big initial, short name
void drawPlaceholder(int idx) {
  for (int y = 3; y < 31; y++)
    for (int x = 3; x < TW - 3; x++)
      if (((x + y) & 3) == 0 && (y & 1)) tile.drawPixel(x, y, pal[2]);
  String n = baseName(names[idx]);
  String ini = n.substring(0, 1); ini.toUpperCase();
  tile.setTextDatum(MC_DATUM);
  tile.setTextColor(pal[3]);
  tile.drawString(ini, TW / 2, 18, 4);
  tile.fillRect(2, 31, TW - 4, 11, pal[2]);
  tile.setTextColor(pal[0]);
  if (n.length() > 7) n = n.substring(0, 7);
  tile.drawString(n, TW / 2, 37, 1);
}

void drawTile(int slot, int idx, bool sel) {
  int x = 4 + (slot % 3) * 52, y = 22 + (slot / 3) * 48;
  tile.fillSprite(pal[3]);
  if (idx < count) {
    tile.fillRect(0, 0, TW, TH, sel ? pal[0] : pal[2]);
    tile.fillRect(2, 2, TW - 4, TH - 4, pal[1]);
    if (!hasCover[idx] || !drawCover(idx)) drawPlaceholder(idx);
    if (sel) tile.drawRect(2, 2, TW - 4, TH - 4, pal[3]);
    if (hasSave[idx]) { tile.fillRect(TW - 9, 3, 6, 6, pal[3]); tile.fillRect(TW - 8, 4, 4, 4, pal[0]); }
  }
  tile.pushSprite(x, y);
}

// ---- "ESP BOY" logo: custom pixel font, 5x7 scaled x2, with shadow ----
const char *LOGO_CHARS = "ESPBOY";
const uint8_t LOGO_FONT[6][7] = {
  {0x1F, 0x18, 0x18, 0x1E, 0x18, 0x18, 0x1F},  // E
  {0x0F, 0x18, 0x18, 0x0E, 0x03, 0x03, 0x1E},  // S
  {0x1E, 0x1B, 0x1B, 0x1E, 0x18, 0x18, 0x18},  // P
  {0x1E, 0x1B, 0x1B, 0x1E, 0x1B, 0x1B, 0x1E},  // B
  {0x0E, 0x1B, 0x1B, 0x1B, 0x1B, 0x1B, 0x0E},  // O
  {0x1B, 0x1B, 0x1B, 0x0E, 0x06, 0x06, 0x06}   // Y
};
void drawLogo(int x, int y) {
  const char *t = "ESP BOY";
  for (int pass = 0; pass < 2; pass++) {       // 0 = shadow, 1 = letters
    int cx = x, d = pass ? 0 : 1;
    uint16_t col = pass ? pal[0] : pal[3];
    for (const char *p = t; *p; p++) {
      if (*p == ' ') { cx += 6; continue; }
      int g = strchr(LOGO_CHARS, *p) - LOGO_CHARS;
      for (int r = 0; r < 7; r++)
        for (int c = 0; c < 5; c++)
          if (LOGO_FONT[g][r] & (0x10 >> c)) tft.fillRect(cx + c * 2 + d, y + r * 2 + d, 2, 2, col);
      cx += 12;
    }
  }
}

void drawHeader(int sel) {
  tft.fillRect(0, 0, 160, 17, pal[2]);
  drawLogo(4, 1);
  tft.setTextColor(pal[1], pal[2]);
  tft.setTextDatum(TR_DATUM);
  tft.drawString(String(sel + 1) + "/" + String(count), 156, 1, 2);
  tft.setTextDatum(TL_DATUM);
  tft.drawFastHLine(0, 17, 160, pal[3]);
  tft.drawFastHLine(0, 18, 160, pal[1]);
  tft.drawFastHLine(0, 20, 160, pal[1]);
}

void drawFooter(int sel) {
  tft.fillRect(0, 116, 160, 12, pal[3]);
  tft.drawFastHLine(0, 116, 160, pal[2]);
  String n = baseName(names[sel]);
  if (n.length() > 21) n = n.substring(0, 20) + ".";
  tft.setTextDatum(TL_DATUM);
  tft.setTextColor(pal[0], pal[3]);
  tft.drawString(n, 4, 119, 1);
  if (hasSave[sel]) { tft.setTextColor(pal[1], pal[3]); tft.drawRightString("SAV", 156, 119, 1); }
}

void drawMenuFull(int sel) {
  tft.fillScreen(pal[3]);
  drawHeader(sel);
  int base = sel / 6 * 6;
  for (int s = 0; s < 6; s++) drawTile(s, base + s, base + s == sel);
  drawFooter(sel);
}

int menu() {
  int sel = cur < count ? cur : 0;
  drawMenuFull(sel);
  while (true) {
    int ns = sel;
    if (pressed(pinL)) ns = sel > 0 ? sel - 1 : count - 1;
    else if (pressed(pinR)) ns = (sel + 1) % count;
    else if (pressed(pinU)) ns = sel >= 3 ? sel - 3 : sel;
    else if (pressed(pinD)) ns = sel + 3 < count ? sel + 3 : count - 1;
    else if (pressed(pinSel)) { nextPalette(); drawMenuFull(sel); waitRelease(); continue; }
    else if (pressed(pinA) || pressed(pinS)) { waitRelease(); return sel; }

    if (ns != sel) {
      if (ns / 6 != sel / 6) { sel = ns; drawMenuFull(sel); }
      else {
        drawTile(sel % 6, sel, false);
        sel = ns;
        drawTile(sel % 6, sel, true);
        drawHeader(sel);
        drawFooter(sel);
      }
      waitRelease();
    }
    delay(10);
  }
}

// ---- pause menu ----
void drawPause(int sel, const char *status) {
  tft.fillRect(8, 10, 144, 108, TFT_BLACK);
  tft.drawRect(8, 10, 144, 108, TFT_WHITE);
  const char *it[6] = {"Resume", "Save", "", "", "", "Exit"};
  for (int i = 0; i < 6; i++) {
    int y = 13 + i * 16;
    bool s = i == sel;
    tft.fillRect(10, y, 140, 15, s ? TFT_WHITE : TFT_BLACK);
    tft.setTextColor(s ? TFT_BLACK : TFT_WHITE, s ? TFT_WHITE : TFT_BLACK);
    String t = i == 2 ? String("Palette: ") + PAL_NAMES[palIdx]
             : i == 3 ? String("Screen: ") + VIEW_NAMES[viewIdx]
             : i == 4 ? String("Rotation: ") + (flipped ? "180" : "Normal")
             : String(it[i]);
    tft.drawString(t, 14, y, 2);
  }
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.drawString(status, 14, 109, 1);
}

bool pauseMenu() {  // true = exit to menu
  int sel = 0;
  drawPause(sel, "");
  while (true) {
    if (pressed(pinU) || pressed(pinL)) { sel = (sel + 5) % 6; drawPause(sel, ""); waitRelease(); }
    else if (pressed(pinD) || pressed(pinR)) { sel = (sel + 1) % 6; drawPause(sel, ""); waitRelease(); }
    else if (pressed(pinA)) {
      waitRelease();
      if (sel == 0) return false;
      if (sel == 1) { saveGame(true); drawPause(sel, "Saved!"); }
      if (sel == 2) { nextPalette(); drawPause(sel, ""); }
      if (sel == 3) { viewIdx = (viewIdx + 1) % NVIEW; prefs.putUChar("view", viewIdx); drawPause(sel, ""); }
      if (sel == 4) { flipped = !flipped; prefs.putBool("flip", flipped); applyFlip(); tft.fillScreen(TFT_BLACK); drawPause(sel, ""); }
      if (sel == 5) return true;
    }
    else if (pressed(pinS) && !pressed(pinSel)) { waitRelease(); return false; }
    delay(10);
  }
}

// ---- game ----
const uint32_t FRAME_US = 16742;
uint32_t nextFrame = 0;
int skipped = 0;
bool playing = false;

bool startGame(int idx) {
  cur = idx;
  if (mapped) { esp_partition_munmap(romHandle); mapped = false; }
  rom = nullptr;

  File f = SD.open("/" + String(names[idx]));
  if (!f) { msg("Cannot open"); return false; }
  size_t n = f.size();
  if (n == 0 || n > romPart->size) { f.close(); msg("ROM too large"); return false; }

  String key = String(names[idx]) + ":" + String((unsigned)n);
  if (prefs.getString("romkey", "") != key) {
    prefs.putString("romkey", "");
    tft.fillScreen(TFT_BLACK);
    tft.setTextColor(TFT_YELLOW, TFT_BLACK);
    tft.drawString("Copying ROM...", 4, 56, 2);
    esp_partition_erase_range(romPart, 0, (n + 4095) & ~4095);
    static uint8_t buf[4096];
    size_t off = 0, r;
    while (off < n && (r = f.read(buf, sizeof(buf))) > 0) {
      esp_partition_write(romPart, off, buf, r);
      off += r;
    }
    prefs.putString("romkey", key);
  }
  f.close();

  const void *ptr;
  if (esp_partition_mmap(romPart, 0, n, ESP_PARTITION_MMAP_DATA, &ptr, &romHandle) != ESP_OK) {
    msg("mmap fail"); return false;
  }
  mapped = true;
  rom = (const uint8_t *)ptr;

  memset(cram, 0, sizeof(cram));
  if (gb_init(&gb, &rom_read, &cram_read, &cram_write, &gb_err, NULL) != GB_INIT_NO_ERROR) { msg("gb_init fail"); return false; }
  gb_init_lcd(&gb, &draw_line);
  saveSize = gb_get_save_size(&gb);
  if (saveSize > sizeof(cram)) saveSize = sizeof(cram);
  if (saveSize) {
    File s = SD.open(savePath(names[idx]));
    if (s) { s.read(cram, saveSize); s.close(); }
  }
  dirty = false;
  tft.fillScreen(TFT_BLACK);
  nextFrame = micros();
  skipped = 0;
  return true;
}

void setup() {
  Serial.begin(115200);
  for (int p : allPins) pinMode(p, INPUT_PULLUP);
  pinMode(5, OUTPUT); digitalWrite(5, HIGH);
  pinMode(4, OUTPUT); digitalWrite(4, HIGH);

  tft.init();
  tft.setRotation(3);
  tft.setSwapBytes(true);

  tile.setColorDepth(16);
  tile.createSprite(TW, TH);

  prefs.begin("gb", false);
  palIdx = prefs.getUChar("pal", 0) % NPAL;
  applyPalette();
  viewIdx = prefs.getUChar("view", 1) % NVIEW;
  flipped = prefs.getBool("flip", false);
  applyFlip();

  romPart = esp_partition_find_first(ESP_PARTITION_TYPE_DATA, (esp_partition_subtype_t)0x40, "rom");
  if (!romPart) fail("No partition");

  if (!SD.begin(4, tft.getSPIinstance(), 20000000)) fail("SD fail");
  SD.mkdir("/saves");
  listGames();
  if (count == 0) fail("No .gb files on SD");
}

void loop() {
  if (!playing) {
    playing = startGame(menu());
    return;
  }

  if (pressed(pinS) && pressed(pinSel)) {
    waitRelease();
    if (pauseMenu()) { saveGame(false); playing = false; return; }
    tft.fillScreen(TFT_BLACK);
    nextFrame = micros();
    skipped = 0;
  }

  uint8_t j = 0xFF;
  if (pressed(pinU)) j &= ~JOYPAD_UP;
  if (pressed(pinD)) j &= ~JOYPAD_DOWN;
  if (pressed(pinL)) j &= ~JOYPAD_LEFT;
  if (pressed(pinR)) j &= ~JOYPAD_RIGHT;
  if (pressed(pinA)) j &= ~JOYPAD_A;
  if (pressed(pinB)) j &= ~JOYPAD_B;
  if (pressed(pinS)) j &= ~JOYPAD_START;
  if (pressed(pinSel)) j &= ~JOYPAD_SELECT;
  gb.direct.joypad = j;

  gb_run_frame(&gb);

  int32_t late = (int32_t)(micros() - nextFrame);
  if (late > (int32_t)FRAME_US && skipped < 2) skipped++;
  else { tft.pushImage(0, 0, 160, 128, fb); skipped = 0; }
  nextFrame += FRAME_US;
  if ((int32_t)(micros() - nextFrame) > 50000) nextFrame = micros();
  else while ((int32_t)(micros() - nextFrame) < 0) {}

  if (dirty && millis() - lastWrite > 2000) saveGame(false);
}
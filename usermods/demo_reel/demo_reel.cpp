#include "wled.h"

/*
 * Demo Reel 100 - port of FastLED's "DemoReel100" example by Mark Kriegsman (2014, MIT license).
 * Cycles through: rainbow, rainbow with glitter, confetti, sinelon, juggle, bpm.
 *
 * Sliders: speed = base hue rotation, intensity = glitter chance, custom1 = seconds per pattern.
 * The palette selector applies to the bpm pattern (PartyColors in the original).
 *
 * The original draws at 120 fps. WLED renders slower, so the trail patterns are advanced
 * in virtual 120 fps frames to keep the same fade length and confetti density.
 */

#define DEMOREEL_PATTERNS 6
#define DEMOREEL_FPS      120

// SEGENV.aux0 = current pattern, SEGENV.step = time the pattern started,
// SEGENV.aux1 = virtual frame counter (low 16 bits)
static void mode_demoreel(void) {
  const uint16_t frame = uint64_t(strip.now) * DEMOREEL_FPS / 1000;

  if (SEGENV.call == 0) {
    SEGENV.aux0 = 0;
    SEGENV.aux1 = frame - 1;
    SEGENV.step = strip.now;
    SEGMENT.fill(BLACK);
  }

  const uint32_t duration = 1000UL * max(1, int(SEGMENT.custom1));
  if (strip.now - SEGENV.step >= duration) {
    SEGENV.aux0 = (SEGENV.aux0 + 1) % DEMOREEL_PATTERNS;
    SEGENV.step = strip.now;
  }

  unsigned frames = uint16_t(frame - SEGENV.aux1);
  if (frames > 8) frames = 8; // don't try to catch up after a stall
  SEGENV.aux1 = frame;

  // one hue step every 20 ms at the default speed of 128
  const uint8_t hue = uint64_t(strip.now) * SEGMENT.speed / (20 * 128);

  switch (SEGENV.aux0) {
    case 0:   // rainbow
    case 1: { // rainbow with glitter
      for (unsigned i = 0; i < SEGLEN; i++) {
        SEGMENT.setPixelColor(i, CRGB(CHSV(uint8_t(hue + i * 7), 240, 255)));
      }
      if (SEGENV.aux0 == 1 && hw_random8() < SEGMENT.intensity) {
        SEGMENT.addPixelColor(hw_random16(SEGLEN), WHITE, false);
      }
      break;
    }
    case 2: // confetti
      for (unsigned f = 0; f < frames; f++) {
        SEGMENT.fadeToBlackBy(10);
        SEGMENT.addPixelColor(hw_random16(SEGLEN), CRGB(CHSV(uint8_t(hue + hw_random8(64)), 200, 255)), false);
      }
      break;
    case 3: // sinelon
      for (unsigned f = 0; f < frames; f++) {
        SEGMENT.fadeToBlackBy(20);
      }
      if (frames) SEGMENT.addPixelColor(beatsin16_t(13, 0, SEGLEN - 1), CRGB(CHSV(hue, 255, 192)), false);
      break;
    case 4: // juggle
      for (unsigned f = 0; f < frames; f++) {
        SEGMENT.fadeToBlackBy(20);
      }
      for (unsigned i = 0; i < 8; i++) {
        const unsigned pos = beatsin16_t(i + 7, 0, SEGLEN - 1);
        const CRGB dot = CRGB(CHSV(uint8_t(i * 32), 200, 255));
        SEGMENT.setPixelColor(pos, SEGMENT.getPixelColor(pos) | RGBW32(dot.r, dot.g, dot.b, 0));
      }
      break;
    default: { // bpm
      const uint8_t beat = beatsin8_t(62, 64, 255);
      for (unsigned i = 0; i < SEGLEN; i++) {
        SEGMENT.setPixelColor(i, ColorFromPalette(SEGPALETTE, uint8_t(hue + i * 2), uint8_t(beat - hue + i * 10)));
      }
      break;
    }
  }
}
static const char _data_FX_MODE_DEMOREEL[] PROGMEM = "Demo Reel 100@Hue speed,Glitter,Seconds per pattern;;!;1;sx=128,ix=80,c1=10,pal=6";

class DemoReelUsermod : public Usermod {
 public:
  void setup() override {
    strip.addEffect(255, &mode_demoreel, _data_FX_MODE_DEMOREEL);
  }
  void loop() override {}
};

static DemoReelUsermod demo_reel;
REGISTER_USERMOD(demo_reel);

# Demo Reel 100

A port of FastLED's `DemoReel100` example (Mark Kriegsman, 2014, MIT license) as a WLED effect.
It cycles through rainbow, rainbow with glitter, confetti, sinelon, juggle and bpm.

Enable it in `platformio_override.ini`:

```ini
custom_usermods = demo_reel
```

Then pick **Demo Reel 100** in the effect list. Sliders set the hue speed, glitter amount
and seconds per pattern. The palette applies to the bpm pattern.

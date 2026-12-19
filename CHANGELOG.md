# Changelog

## 0.3.0

- DJI theme: the console in the look of DJI's own menus (translucent panels, a yellow focus ring, green switches,
  icon-over-label tabs, steppers, a humanist font); DJI's menus keep their stock colors. Needs SDK 1.5.0 and `core.settings` 1.9.0.
- The theme's layout and control looks go to `<run>/ui/style_ext`, installed by atomic rename before the palette file;
  a console without `tg_style_ext` still reads the palette file.
- Violet is removed to make room: a setting holds at most 16 choices, and a host without the longer list's schema
  rejects the mod. A saved Violet falls back to Tinkerglass.

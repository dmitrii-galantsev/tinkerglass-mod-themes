# Themes

Matching palettes for the tinkerglass console and DJI's stock UI on Goggles 3,
firmware 01.00.1600.

Choose **More → tinkerglass → Mods → Themes → Theme**:

| Theme | Accent | Surfaces |
|---|---|---|
| Original | Each UI's original | Unchanged |
| Tinkerglass | Teal | Blue-green black |
| DJI | Yellow (`#FFCC00`) | DJI's own menu look: translucent dark grey panels, a yellow focus ring, green switches, icon-over-label tabs, a humanist font. DJI's menus are left as they are |
| Ember | Peach | Warm brown-black |
| Ocean | Blue | Navy |
| Joshua | Blue violet (`#8A2BE2`) | Deep plum |
| Neon | Electric green (`#18FF62`) | Forest-black |
| Windows 98 | Navy | Silver grey, raised edges, square corners |
| XP Classic | Dark blue | Warm grey, raised edges, square corners |
| Windows XP | Blue | Cream with a blue frame |
| Windows 7 | Blue | Translucent glass |
| TempleOS | Yellow | The 16 VGA colors: blue and black, square corners |
| Hannah Montana Linux | Pink | Purple-black, pink and purple title band |
| Bebian | Purple | Dark grey, purple title band |
| Ubuntu | Orange (`#E95420`) | Aubergine |
| Custom | Configurable | Configurable |

The Windows looks and TempleOS also change the console's shapes: a title band behind headings, check
boxes for switches and trackbars for sliders. Hannah Montana Linux and Bebian have the title band only. Windows 98 and XP Classic have bevelled edges.
The card of Windows 7 is translucent, so the goggles' own UI shows through the console.
DJI's menus get the colors of a look, not its shapes.

DJI also changes the console's layout and controls (row height, the rail, the focus ring, switches, steppers, the font) through a
second file, `<run>/ui/style_ext`. A console without that (older than `core.settings` 1.9.0 and SDK 1.5.0) shows DJI's colors and
shapes only; `mod.json` asks for the newer one, so an old platform does not install this version. DJI's menus are not recolored:
the stock UI already is the look.

**Dark mode** (on by default) is for every theme but Original, DJI and Custom (DJI has no light look). Off, the console uses
the theme's light variant; for a Windows look or TempleOS that is its original light appearance. DJI's
menus keep the dark palette in both modes, because their text stays white.

The web panel previews the active palette, switches themes and Dark mode, and exposes color
pickers for all 16 palette roles when **Custom** is chosen (stored in
`data/themes/custom.conf`). Changes apply live without restarting the goggles UI.
From the host CLI: `./tg config themes palette=Ember dark=0`. Removing the mod or
choosing **Original** restores stock colors cleanly.

Each line in `custom.conf` has the form `role=#RRGGBB`. Missing roles fall back to
the Tinkerglass palette; RGB changes preserve each role's existing opacity
(including translucent dividers). Diagnostic rows and error details retain
protected readable surfaces and inks.

## Add a theme

1. Add its name to `theme.names` in [contract.json](contract.json) and to `palette.options` and
   `dark.when` in [mod.json](mod.json). A setting holds at most 16 choices and the list is full:
   replace a theme, or raise the platform's limit first (`contract/mod.schema.json`, `MAX_OPTS` in
   `core.settings`, `Field.options` in `device/core/link/nanopb.options`).
2. Add its 16 colors to `theme` (opaque but for `line`: DJI's menus use them too; a translucent
   console palette goes into `theme_console`) and its light variant to `theme_light`, under the name in lower
   case with `_` for other characters. Values are `0xAARRGGBB` as decimal numbers, in `roles` order.
3. For other shapes, add a `tg_style` to `theme_style` and `theme_light_style`, in
   `style_fields` order (`device/sdk/tg_palette.h` describes the fields); for layout and control looks, a `tg_style_ext` to
   `theme_ext` and `theme_light_ext`, in `ext_fields` order.
4. Add the name to `THEMES` in [palette.h](palette.h), and the style and extension to their tables.
5. Run `./tg dev build` and the tests: they check the contrast of text on every surface.

## Rendering

The 16 core palette roles and stock color matches live in [contract.json](contract.json).
When a non-Original palette is active, the mod publishes a `tg_palette_file`
snapshot (a `tg_style_file` when the theme has shapes, and a `tg_style_ext_file` in `<run>/ui/style_ext` when it has layout and control looks) to `<run>/ui/palette` for the console and recolors DJI's stock Embedded
Wizard primitives/bitmaps in memory on the UI thread. Both files are installed by atomic rename, `style_ext` first;
choosing **Original** leaves
both UIs untouched and removes `<run>/ui/palette` and `<run>/ui/style_ext`.

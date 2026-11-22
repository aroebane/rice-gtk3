# rice-gtk3

The GTK 3 engine of the rice theming system: a compiled C generator that writes a
theme named `rice` from one config and one palette file. The stylesheet is written
from scratch. The only motion is a colour-only transition (see `[Motion]`). No external theme
engine.

- `rice-gtk3-css`: writes `<themes>/rice/gtk-3.0/` (`gtk.css`, `gtk-dark.css`) and
  `index.theme`; `--settings FILE` also writes a GTK `settings.ini`.
- `rice-gtk3-env`: writes `rice-gtk3.env` (`GTK_THEME=rice` and `XDG_DATA_DIRS`), or
  writes nothing and exits non-zero if the theme is not there.

## Build

    make build
    make check          # format-check, test, lint (clang-tidy)
    make compdb         # compile_commands.json for clangd, via bear

Needs GLib, meson, ninja, and `rice-colors`, `rice-ini` and `rice-design` installed (found with
pkg-config; set `PKG_CONFIG_PATH` if they are outside the default path). Everything
lands in `.build/`.

## Install

    make install                 # PREFIX defaults to ~/.local
    make install PREFIX=<dir>

Binaries go to `PREFIX/bin`, samples to `PREFIX/share/rice-gtk3/`. `make uninstall`
removes them. Nothing is written to system directories or to your config, and no sudo
is needed.

## Use

    rice-gtk3-css --out ~/.themes        # writes ~/.themes/rice
    rice-gtk3-env                        # writes rice-gtk3.env beside the config
    GTK_THEME=rice <app>

GTK looks a theme up in `$XDG_DATA_HOME/themes`, `~/.themes`, then each
`$XDG_DATA_DIRS` entry + `/themes`. `rice-gtk3-env` exports the parent of `themes/`.

## Config

`$RICE_GTK3_CONFIG`, else `$XDG_CONFIG_HOME/rice/gtk3.conf`. Systemd-style INI; see
`data/gtk3.conf` (every value there is the built-in default). Sizes (control height,
padding, spacing, scrollbar width, indicator size) and `Radius` come from `[Shape]`;
the stylesheet derives its measurements from them.

Colors come from a palette file, the base layer: `[Source] Path=` (default
`gtk3-palette.ini` beside the config). It holds the thirteen palette roles and
`[Theme] Mode=` (light or dark); `[Colors]` in `gtk3.conf` overrides it key by key.
`[Style] ColorScheme=dark|light` in `gtk3.conf` overrides the palette's `Mode`. See
`data/gtk3-palette.ini`.

`[Fonts] General=` and `[Icons] Theme=` do not change the stylesheet: they are written to
the `settings.ini` that `rice-gtk3-css --settings FILE` produces (as `gtk-font-name` and
`gtk-icon-theme-name`).

`rice-gtk3-css` prints the config's problems to stderr, and the unknown keys with them. When
there are no problems, unknown keys are printed only if `RICE_GTK3_DEBUG` is set (any value).

## Designs

A design is an INI file of data that sets corner shapes and metrics; nothing in it runs.
Pick one in `gtk3.conf` with `[Design] Name=soft` (or `Path=` for a file), or with
`$RICE_GTK3_DESIGN` (name) / `$RICE_GTK3_DESIGN_PATH` (file), which win over the config.
A name is looked up as `<name>.ini` in `$RICE_GTK3_DESIGN_DIR`, then `<config dir>/designs`,
then `<prefix>/share/rice-gtk3/designs`. Three ship: `sharp` (the plain look, byte-identical
to no design), `soft`, `industrial`.

Layers, later wins: built-in defaults, the design (its `Inherits=` parents first), the
palette file, `gtk3.conf` (`[Shape]` keys and `[Shape.<family>]`). So `[Shape] Radius=` in the
config overrides the design's radii, and `[Shape] Spacing=` its metrics.

A design file reads (schema 1): `[Design]` Name, Schema, Family, Inherits; `[Radius]` the
scale none xs sm md lg xl xxl (px); `[Border]` Width; `[Metrics]` Spacing, Padding,
ControlHeight, ScrollBarWidth, IndicatorSize, FocusWidth, FocusOffset; `[Typography]`
General; `[Shape.<family>]` for window frame surface dialog headerbar button input menu
popover tooltip tab row badge indicator check radio switch scrollbar slider progress focus,
with Shape (sharp, rounded, chamfered, cut, capsule, asymmetric), Radius, Chamfer, Cut
(px, or `full`), and TopLeft/TopRight/BottomRight/BottomLeft as `<treatment> [px]`.
`Family=` is a preset for every family: sharp, rounded, chamfered, cut, asymmetric,
capsule, adaptive. Per family the order is: its `[Shape.<family>]` block, legacy
`[Shape] Radius`, the preset, the scale slot, the built-in default.

What GTK 3 CSS can draw is `border-radius` only (uniform or per corner; fractional px are
fine; border widths are whole px because GTK rounds them). The engine declares this as
capabilities (`fractional_radius` yes, `fractional_border` no, shown in `--dump-design`); a
toolkit that cannot draw a fraction gets it rounded and reported as a downgrade. So: chamfer and cut are drawn as a rounded corner of the same size (a size of 0 is
sharp); a capsule is half of the shorter side where the box is known (check, radio, switch,
slider, scrollbar) and a radius GTK clamps to the box otherwise (GTK scales all four corners by
one factor when two neighbours do not fit, so this is a pill only when every corner of the family is
a capsule; a capsule corner beside other corners in a box of unknown size is drawn as the largest
scale radius and reported); asymmetric is per-corner;
adaptive limits the radius to a third of the shorter side. A radius is checked against the
known box of the component and moved down to half of it. Lengths are 0..200 px, metrics
keep their ranges; a value outside is moved in and reported.

`rice-gtk3-css --fidelity` prints, per family, what was asked and what is drawn, then the
downgrades, clamps, unknown keys and problems. `--dump-design` prints the resolved design
as sorted `key=value` lines for diffing. Neither writes files. The dialog, headerbar,
badge and indicator families resolve but no rule of this stylesheet uses them yet.

GTK 3 CSS has no `outline-radius`: the focus ring follows the corners of the widget it surrounds.

## State behaviour (gtk3.conf)

The state model is the one of rice-gtk4: the same sections, keys and defaults, and the same
state precedence (disabled, pressed, selected, hover). See `data/gtk3.conf` for every key.

- `[State]`, `[Contrast]`, `[Focus]`, `[Selection]`, `[Motion]`: hover and pressed layers, the
  disabled amounts, `StatusTint`, `PointerHover`, the contrast floors, the ring mode, the selection
  look and the colour-only transitions. The contrast guard raises a border, focus, accent or primary
  colour that misses its floor and prints each correction on stderr (`Enforce=false` only reports).
  The palette file can carry `[State]`, `[Contrast]` and `[Motion]` too; `gtk3.conf` wins key by key.
- `[Control]` in the palette carries the producer's own state colours (`hoverSurface`,
  `pressedSurface`, `containerHover`, `containerPressed`, `primaryHover`, `primaryPressed`,
  `disabledText`); they replace the engine's derivation of the same name.
- `[Control.outline]`, `[Control.flat]`, `[Control.solid]` give, per emphasis, the role painted in
  each state (slots `restBorder`, `hoverBorder`, `pressedFill`, `pressedBorder`, `selectFill`,
  `selectText`, `selectBorder`, `disabledFill`, `disabledBorder`). A boundary a profile turns off is
  transparent, so a box never changes size; a slot left out keeps the engine's own look.
- `[Emphasis]` sets how a family of controls rests (`Button`, `Input`, `Tab`, `Row`, `MenuItem` as
  `outline`, `flat` or `solid`). `[Element.<id>]` overrides one element of
  `data/element-hooks.yaml` (`Fill`, `Text`, `Border`, `Radius`, `BorderWidth`, `PaddingX`,
  `PaddingY`, `MinHeight`, `Emphasis`); an unknown id, key or value is reported and skipped.

### How the controls are sized and filled

- A text field, spin button and search field rest on `@input_fill`: the base lifted by one hover
  layer, so an empty field is visible on a surface of the same colour. In a header bar, toolbar,
  action bar, search bar, popover or info bar (which sit on the raised surface) the field lifts
  from the button fill instead. There is no knob of its own; `[State] HoverLayer` sets the lift.
  `[Emphasis] Input=flat` or `solid` replaces this fill, as it does for the other families.
  A text view and `.view` stay on the plain base.
- Every control is one `ControlHeight` tall, border included. A notebook tab is the same, and the
  tab header adds no padding around it, so a tab strip is as tall as a button.
- An icon-only button is square at every GTK icon size, and so are the menu, scale and volume
  buttons, whose icon GTK 3 puts straight into the button (they get `padding: 0` like an
  `image-button`; a label or box inside takes the padding).
- Parts GTK 3 draws as builtin `arrow` nodes (menu scroll arrows, notebook tab scroll arrows) are
  styled by node, since GTK 3 does not fall back to Adwaita behind a loaded theme. The keys of the
  shortcuts window (`.keycap`) and the step list of an assistant (`assistant .sidebar label`) are
  themed with the button and flat-selection paint.
- Notebook tabs add no gap between them, as in the GTK 4 theme. A tool button with only
  an icon is square like any icon button (GTK 3 gives it both `image-button` and `text-button`).
- A popup window (menu, combo list) wears no window border or fill of its own, so the menu's frame
  is the only outline. A scrolled window with a frame owns the one border: the implicit viewport
  around a list box adds none, and an inline toolbar under a framed list joins it square.

### What GTK 3 CSS cannot do

- `[Focus] Visible=always` is accepted and reported as a downgrade. GTK 3 has no `:focus-visible`
  (the parser reads it as `:focus`) and draws the ring only for keyboard focus, so the stylesheet
  cannot show it on a pointer-focused control.
- The icon size inside a toolbar is not a style: GTK 3.24 ignores `gtk-toolbar-icon-size` and
  `gtk-icon-sizes` for `GtkToolbar` (24 px unless the app sets it), so the theme can only keep the
  button around the icon square.
- There is no `border-spacing`: the gap between a button's icon and label is an image margin.
- There is no `:has()`: a group whose look depends on a child state uses the sibling rules of
  `.linked` instead.

## Licence

GPL-3.0-or-later (`LICENSE`). The stylesheet and generator are written from scratch; see
`NOTICE` and `CREDITS.md`.

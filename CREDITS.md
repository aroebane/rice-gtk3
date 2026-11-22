# Credits

rice-gtk3 is distributed under GPL-3.0-or-later (see `LICENSE`, `NOTICE`).

The stylesheet and the generator are written from scratch. No code, stylesheet text, icon or
other asset of the projects below is copied into rice-gtk3. They were read as references, and
they inspired measurements, state behaviour and structure. They are credited here with thanks
to their authors. The licence of each is listed so that a reader can see what it is; none of
those licences applies to rice-gtk3.

Each entry gives the upstream repository, the commit that was read and the licence as stated in
that commit.

## Main inspiration

### GTK 3
- Upstream: https://gitlab.gnome.org/GNOME/gtk (branch `gtk-3-24`, commit `bac4a94`, 2026-10-29,
  version 3.24.53).
- Licence: LGPL-2.1-or-later, as stated in `meson.build` and in the source file headers. `COPYING`
  is the older LGPL 2 text.
- Inspired: the CSS node names and the selector rules the stylesheet targets, the theme lookup and
  the way the toolkit draws its built-in Adwaita nodes (the nodes this stylesheet has to style
  itself because GTK 3 does not fall back to Adwaita behind a loaded theme), and the box and
  border-radius geometry the corner shapes are checked against.

## Also studied

These were read for the GTK 3 and GTK 4 engine work. The licence line is what the commit states.

| Project | Upstream | Commit | Licence |
|---|---|---|---|
| libadwaita | https://gitlab.gnome.org/GNOME/libadwaita | `39fff66` | LGPL-2.1-or-later (SPDX tag in sources) |
| adw-gtk3 | https://github.com/lassekongo83/adw-gtk3 | `47922ed` | LGPL-2.1 text in `LICENSE` |
| libadapta | https://github.com/xapp-project/libadapta | `ac83b1b` | LGPL-2.1-or-later (SPDX tag in sources) |
| Gradience | https://github.com/GradienceTeam/Gradience | `f965109` | GPL-3.0 (`LICENSE`) |
| arc-theme | https://github.com/jnsh/arc-theme | `94ac8c7` | GPL-3.0 (`COPYING`) |
| materia-theme | https://github.com/nana-4/materia-theme | `d7f59a3` | GPL-2.0 (`COPYING`) |
| mint-themes | https://github.com/linuxmint/mint-themes | `6c6095d` | no licence file in the commit read |
| gtk3-classic | https://github.com/lah7/gtk3-classic | `6bcabbe` | LGPL 2 text in `COPYING`; its README says the patches follow GTK 3's licence |
| gnome-themes-extra | https://gitlab.gnome.org/GNOME/gnome-themes-extra | `7cdb6c7` | LGPL-2.1 text in `LICENSE`; the source file read states LGPL 2.1 or later |

## Shared with rice-gtk4

The design language, the state model and the contrast rules of rice-gtk3 are those of rice-gtk4,
and the references listed in the `CREDITS.md` of rice-gtk4 inspired them. They are not repeated
here: the commit and the licence of each are recorded there, where they were checked.

## Dependencies

Linked, not bundled; see `NOTICE`: rice-colors (GPL-3.0-or-later), rice-ini (GPL-3.0-or-later),
rice-design (GPL-3.0-or-later), GTK 3 (LGPL-2.1-or-later).

/* rice-gtk3 core: config + palette file -> one theme record, derived with rice-colors.
 * No GTK in here, so the generator tools stay small.
 * SPDX-License-Identifier: GPL-3.0-or-later */
#ifndef RICEGTK3_THEME_H
#define RICEGTK3_THEME_H

#include <glib.h>
#include <rice-colors/rice-colors.h>

#include "design.h"

typedef ricecol_rgba_t r3_color;

typedef enum {
    R3_CTL_SELECTION,
    R3_CTL_SELECTION_TEXT,
    R3_CTL_TRACK,
    R3_CTL_TRACK_HOVER,
    R3_CTL_THUMB,
    R3_CTL_THUMB_HOVER,
    R3_CTL_THUMB_ACTIVE,
    R3_CTL_VISITED,
    R3_CTL_TAB_TEXT,
    R3_CTL_DISABLED_STRONG,
    R3_CTL_BORDER_SUBTLE,
    R3_CTL_BORDER_RULE,
    R3_CTL_BORDER_RESTING_LINK,
    /* The shell's own state colours; each replaces the engine's derivation of the same name. */
    R3_CTL_HOVER_SURFACE,
    R3_CTL_PRESSED_SURFACE,
    R3_CTL_CONTAINER_HOVER,
    R3_CTL_CONTAINER_PRESSED,
    R3_CTL_PRIMARY_HOVER,
    R3_CTL_PRIMARY_PRESSED,
    R3_CTL_DISABLED_TEXT,
    R3_CTL_COUNT
} r3_ctl;

/* What the producer's behaviour profile paints, per emphasis and state ([Control.outline],
 * [Control.flat], [Control.solid] of the palette file). The file names a role; the engine gives the
 * colour, so its own overrides and the contrast guard still apply. */
typedef enum { R3_PE_OUTLINE, R3_PE_FLAT, R3_PE_SOLID, R3_PE_COUNT } r3_paint_emph;
typedef enum {
    R3_PS_REST_BORDER,
    R3_PS_HOVER_BORDER,
    R3_PS_PRESSED_FILL,
    R3_PS_PRESSED_BORDER,
    R3_PS_SELECT_FILL,
    R3_PS_SELECT_TEXT,
    R3_PS_SELECT_BORDER,
    R3_PS_DISABLED_FILL,
    R3_PS_DISABLED_BORDER,
    R3_PS_COUNT
} r3_paint_slot;
typedef enum {
    R3_ROLE_UNSET, /* the slot was not given: the engine's own look */
    R3_ROLE_NONE,
    R3_ROLE_SURFACE,
    R3_ROLE_HOVER_SURFACE,
    R3_ROLE_FOCUS_SURFACE,
    R3_ROLE_PRESSED_SURFACE,
    R3_ROLE_CONTAINER,
    R3_ROLE_CONTAINER_HOVER,
    R3_ROLE_CONTAINER_PRESSED,
    R3_ROLE_CURRENT_CONTAINER,
    R3_ROLE_DISABLED_SURFACE,
    R3_ROLE_PRIMARY,
    R3_ROLE_PRIMARY_HOVER,
    R3_ROLE_PRIMARY_FOCUS,
    R3_ROLE_PRIMARY_PRESSED,
    R3_ROLE_TEXT,
    R3_ROLE_MUTED,
    R3_ROLE_CONTAINER_TEXT,
    R3_ROLE_CURRENT_TEXT,
    R3_ROLE_DISABLED_TEXT,
    R3_ROLE_PRIMARY_TEXT,
    R3_ROLE_OUTLINE,
    R3_ROLE_FOCUS,
    R3_ROLE_HOVER,
    R3_ROLE_CURRENT,
    R3_ROLE_DISABLED_BORDER,
    R3_ROLE_COUNT
} r3_role;

/* Config-driven behaviour of the states (sections [State] [Contrast] [Focus] [Selection]
 * [Motion] of gtk3.conf). Every field has a range check. */
typedef enum { R3_FOCUS_INSET, R3_FOCUS_OUTER, R3_FOCUS_BORDER } r3_focus_mode;

typedef struct {
    double hover_layer;        /* text washed over a fill on hover, 0..0.5 */
    double pressed_layer;      /* same, pressed, 0..0.5 */
    double disabled_content;   /* text weight of a disabled control over its surface, 0..1 */
    double disabled_container; /* fill weight of a disabled control over the window, 0..1 */
    double text_contrast;      /* floor for text roles against their surfaces, 1..21 */
    double boundary_contrast;  /* floor for borders, focus and accent, 1..21 */
    gboolean enforce;          /* TRUE: raise a failing role; FALSE: only report it */
    r3_focus_mode focus_mode;
    gboolean selection_solid;    /* TRUE: selection is the primary fill, FALSE: tonal container */
    gboolean selection_boundary; /* a selected control draws a boundary in the primary colour */
    gboolean motion;             /* colour-only state transitions */
    int motion_ms;               /* 0..1000 */
    double status_tint;          /* status colour weight over the base in an infobar fill, 0..1 */
    /* FALSE: a hovered control looks like a resting one (keyboard-first) */
    gboolean pointer_hover;
    /* the ring shows on a pointer-focused control too, not only by keyboard */
    gboolean focus_always;
} r3_knobs;

/* [Emphasis]: how a family of controls rests. DEFAULT leaves the template's choice. */
typedef enum { R3_EMPH_DEFAULT, R3_EMPH_OUTLINE, R3_EMPH_FLAT, R3_EMPH_SOLID } r3_emphasis;
typedef enum {
    R3_EF_BUTTON,
    R3_EF_INPUT,
    R3_EF_TAB,
    R3_EF_ROW,
    R3_EF_MENUITEM,
    R3_EF_COUNT
} r3_emph_family;

/* [Element.<manifest id>]: per-element override of the resting look. Colours are stored as CSS
 * text already validated (`@role` or `#rrggbb[aa]` or `transparent`), numbers as -1 when unset. */
typedef struct {
    char *id; /* a manifest id, checked against element-hooks.yaml */
    char *fill, *text, *border;
    int radius, border_width, pad_x, pad_y, min_height;
    r3_emphasis emphasis;
} r3_element_over;

typedef struct {
    /* The fills and text the toolkit's five states are built from. */
    r3_color window, text, base, button, accent, border, focus, muted;
    r3_color container, container_text, primary, primary_text;
    r3_color positive, warning, negative;
    /* Optional producer roles: surfaceVariant, scrim, and the [Control] extension keys. */
    r3_color surface_variant, scrim;
    r3_color ctl[R3_CTL_COUNT];
    guint32 ctl_set; /* bit i: ctl[i] was given */
    r3_role paint[R3_PE_COUNT][R3_PS_COUNT];
    r3_shape shape;
    r3_knobs knobs;
    GPtrArray *corrections; /* roles the contrast guard raised or found failing */
    r3_emphasis emphasis[R3_EF_COUNT];
    GPtrArray *elements; /* r3_element_over*, in file order */
    r3_design design;
    r3_diag diag; /* clamps and downgrades; problems/unknown above stay the theme's */
    gboolean dark;
    char *font_general; /* NULL: leave GTK's choice */
    char *icon_theme;   /* NULL: leave GTK's choice */
    /* Each "[Section] Key" no reader used, for a typo report. */
    GPtrArray *unknown;
    GPtrArray *problems;
    char *config_path;
} r3_theme;

/* $RICE_GTK3_CONFIG, else $XDG_CONFIG_HOME/rice/gtk3.conf, else ~/.config/rice/gtk3.conf. */
char *r3_config_path(void);
/* Loads path (NULL: r3_config_path()). Never fails: missing files give the built-in look. */
r3_theme *r3_theme_load(const char *path);
void r3_theme_free(r3_theme *t);

/* State layers: text washed over the fill (knobs.hover_layer, knobs.pressed_layer). */
r3_color r3_hover(const r3_theme *t, r3_color fill);
r3_color r3_pressed(const r3_theme *t, r3_color fill);
r3_color r3_disabled_fill(const r3_theme *t, r3_color fill);
r3_color r3_disabled_text(const r3_theme *t, r3_color text);
r3_color r3_mix(r3_color a, r3_color b, double bias_to_b);
double r3_contrast(r3_color a, r3_color b);
r3_color r3_readable_on(r3_color fill, r3_color dark, r3_color light);

void r3_element_over_free(gpointer p);

/* "#rrggbb" into buf (at least 8 bytes). */
void r3_hex(r3_color c, char buf[8]);

#endif

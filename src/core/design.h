/* rice-gtk3 core: design profiles for GTK 3. The generic half (find, inherit, validate, resolve
 * what a family asks for) is rice-design. This file is the GTK 3 half: what CSS can draw, the
 * downgrade from "asked" to "drawn", and the CSS value. It knows nothing about GTK itself.
 * SPDX-License-Identifier: GPL-3.0-or-later */
#ifndef RICEGTK3_DESIGN_H
#define RICEGTK3_DESIGN_H

#include <glib.h>
#include <rice-design/rice-design.h>
#include <rice-ini/rice-ini.h>

/* The numbers the stylesheet is built from (the legacy [Shape] block, now also set by designs). */
typedef struct {
    double radius;       /* legacy [Shape] Radius */
    gboolean radius_set; /* only a config that names Radius overrides the design's radii */
    int border_width, focus_width, focus_offset, spacing, padding;
    int control_height, scrollbar_width, indicator_size;
} r3_shape;

typedef ricedes_family_t r3_family;
typedef ricedes_treatment_t r3_treatment;
#define R3_FAM_WINDOW RICEDES_WINDOW
#define R3_FAM_FRAME RICEDES_FRAME
#define R3_FAM_SURFACE RICEDES_SURFACE
#define R3_FAM_DIALOG RICEDES_DIALOG
#define R3_FAM_HEADERBAR RICEDES_HEADERBAR
#define R3_FAM_BUTTON RICEDES_BUTTON
#define R3_FAM_INPUT RICEDES_INPUT
#define R3_FAM_MENU RICEDES_MENU
#define R3_FAM_POPOVER RICEDES_POPOVER
#define R3_FAM_TOOLTIP RICEDES_TOOLTIP
#define R3_FAM_TAB RICEDES_TAB
#define R3_FAM_ROW RICEDES_ROW
#define R3_FAM_BADGE RICEDES_BADGE
#define R3_FAM_INDICATOR RICEDES_INDICATOR
#define R3_FAM_CHECK RICEDES_CHECK
#define R3_FAM_RADIO RICEDES_RADIO
#define R3_FAM_SWITCH RICEDES_SWITCH
#define R3_FAM_SCROLLBAR RICEDES_SCROLLBAR
#define R3_FAM_SLIDER RICEDES_SLIDER
#define R3_FAM_PROGRESS RICEDES_PROGRESS
#define R3_FAM_FOCUS RICEDES_FOCUS
#define R3_FAM_COUNT RICEDES_FAMILY_COUNT
#define R3_TR_SHARP RICEDES_TR_SHARP
#define R3_TR_ROUNDED RICEDES_TR_ROUNDED
#define R3_TR_CHAMFERED RICEDES_TR_CHAMFERED
#define R3_TR_CUT RICEDES_TR_CUT
#define R3_TR_CAPSULE RICEDES_TR_CAPSULE
#define r3_family_name ricedes_family_name
#define r3_treatment_name ricedes_treatment_name

/* What the toolkit can draw. A length it cannot draw is rounded to whole px and reported. */
typedef struct {
    gboolean fractional_radius; /* GTK 3 CSS parses fractional border-radius */
    gboolean fractional_border; /* GTK rounds border widths */
} r3_caps;

typedef struct {
    r3_caps caps;
    ricedes_t *des; /* the generic design state */
} r3_design;

/* What the loaders say about the input, shared with the theme. Each entry is one line of text.
 * The arrays are borrowed: whoever builds the struct owns them. */
typedef struct {
    GPtrArray *problems;   /* the input is wrong or unusable */
    GPtrArray *unknown;    /* "[Section] Key (file)" nobody reads */
    GPtrArray *clamps;     /* a value moved into its valid range */
    GPtrArray *downgrades; /* a treatment GTK 3 CSS cannot draw, and what replaced it */
} r3_diag;

/* Corner geometry of one family at one size. Corner order is CSS order (TL TR BR BL). */
typedef struct {
    r3_treatment asked[4], drawn[4];
    double radius[4];     /* px of the drawn border-radius; full = R3_FULL_RADIUS */
    double asked_size[4]; /* radius, chamfer or cut size that was asked for */
} r3_geometry;

/* A radius that rounds a whole edge: GTK clamps border-radius to the box (gtkroundedbox.c,
 * gtk_rounded_box_clamp_border_radius), so a very large value is a full pill for any size. */
#define R3_FULL_RADIUS 9999.0

void r3_design_init(r3_design *d);
void r3_design_clear(r3_design *d);

/* Finds and applies the design the config names ($RICE_GTK3_DESIGN_PATH, $RICE_GTK3_DESIGN, or
 * [Design] Path/Name in cfg), with its Inherits chain, and copies its metrics into s. A broken
 * chain applies nothing. */
void r3_design_load(
    r3_design *d, r3_shape *s, const riceini_t *cfg, const char *cfg_path, const r3_diag *dg);

/* Applies the config's [Shape.<family>] blocks on top of the design. */
void r3_design_apply_config(r3_design *d,
                            const riceini_t *cfg,
                            const char *file,
                            const r3_diag *dg);

/* The static box (w x h px, 0: not known) a family's corner radius is checked against. */
void r3_family_box(const r3_shape *s, r3_family f, double *w, double *h);

/* Resolves family f for a box of w x h px (0: unknown), validated and reduced to what GTK 3 CSS
 * border-radius can draw. The downgrade ladder is documented in the README. */
void r3_design_geometry(const r3_design *d,
                        const r3_shape *s,
                        r3_family f,
                        double w,
                        double h,
                        r3_geometry *out,
                        const r3_diag *dg);

/* "4px", or "4px 0px 4px 0px" (TL TR BR BL) when the corners differ. Free with g_free. */
char *r3_geometry_css(const r3_geometry *g);

/* The resolved design, one "key=value" per line, sorted. Free with g_free. */
char *r3_design_dump(const r3_design *d, const r3_shape *s);

/* One line per family: what was asked and what GTK 3 draws. Free with g_free. */
char *r3_design_fidelity(const r3_design *d, const r3_shape *s, const r3_diag *dg);

#endif

/* rice-gtk3 core: theme record -> GTK 3 CSS text. No GTK in here.
 * SPDX-License-Identifier: GPL-3.0-or-later */
#ifndef RICEGTK3_CSS_H
#define RICEGTK3_CSS_H

#include "theme.h"

/* The whole stylesheet: @define-color lines, then the template with the shape numbers filled
 * in. Free with g_free. NULL and *err set if the template names a token nobody defines. */
char *r3_css_render(const r3_theme *t, GError **err);

/* index.theme for the theme dir (Name=rice). Free with g_free. */
char *r3_index_theme(const r3_theme *t);

#endif

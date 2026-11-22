/* rice-gtk3 core: the element manifest (data/element-hooks.yaml) as a table, for [Element.<id>].
 * SPDX-License-Identifier: GPL-3.0-or-later */
#ifndef RICEGTK3_ELEMENTS_H
#define RICEGTK3_ELEMENTS_H

#include <stddef.h>

typedef struct {
    const char *id;
    const char *const *hooks; /* CSS selectors from the manifest, NULL terminated */
} r3_element_def;

extern const r3_element_def r3_element_defs[];
extern const unsigned r3_element_def_count;

/* The manifest entry named id, or NULL. */
const r3_element_def *r3_element_find(const char *id);

#endif

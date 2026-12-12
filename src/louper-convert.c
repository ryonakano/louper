/*
 * SPDX-License-Identifier: GPL-3.0-or-later
 * SPDX-FileCopyrightText: 2021-2026 Ryo Nakano <ryonakaknock3@gmail.com>
 */

#include "louper-convert.h"

#include "louper-common.h"

/**
 * LouperConvert:
 *
 * Converts data types.
 */

/**
 * louper_convert_to_adw_scheme:
 * @str_scheme: (transfer none): string representation of a color scheme
 *
 * Converts string representation of a color scheme to #AdwColorScheme.
 *
 * Returns: a #AdwColorScheme
 */
AdwColorScheme
louper_convert_to_adw_scheme (const char *str_scheme)
{
    g_return_val_if_fail (str_scheme != nullptr, ADW_COLOR_SCHEME_DEFAULT);

    if (g_strcmp0 (str_scheme, LOUPER_COLOR_SCHEME_DEFAULT) == 0) {
        return ADW_COLOR_SCHEME_DEFAULT;
    }

    if (g_strcmp0 (str_scheme, LOUPER_COLOR_SCHEME_FORCE_LIGHT) == 0) {
        return ADW_COLOR_SCHEME_FORCE_LIGHT;
    }

    if (g_strcmp0 (str_scheme, LOUPER_COLOR_SCHEME_FORCE_DARK) == 0) {
        return ADW_COLOR_SCHEME_FORCE_DARK;
    }

    g_warning ("Unsupported color scheme string: %s", str_scheme);
    return ADW_COLOR_SCHEME_DEFAULT;
}

/**
 * louper_convert_to_str_scheme:
 * @adw_scheme: a #AdwColorScheme
 *
 * Converts #AdwColorScheme to string representation of a color scheme.
 *
 * Returns: (transfer none): string representation of a color scheme
 */
const char *
louper_convert_to_str_scheme (AdwColorScheme adw_scheme)
{
    switch (adw_scheme) {
    case ADW_COLOR_SCHEME_DEFAULT:
        return LOUPER_COLOR_SCHEME_DEFAULT;
    case ADW_COLOR_SCHEME_FORCE_LIGHT:
        return LOUPER_COLOR_SCHEME_FORCE_LIGHT;
    case ADW_COLOR_SCHEME_FORCE_DARK:
        return LOUPER_COLOR_SCHEME_FORCE_DARK;
    default:
        g_warning ("Unsupported color scheme: %u", adw_scheme);
        return LOUPER_COLOR_SCHEME_DEFAULT;
    }
}

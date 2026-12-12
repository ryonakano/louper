/*
 * SPDX-License-Identifier: GPL-3.0-or-later
 * SPDX-FileCopyrightText: 2021-2026 Ryo Nakano <ryonakaknock3@gmail.com>
 */

#include "config.h"

#include "louper-application.h"

#include <adwaita.h>
#ifdef USE_GRANITE
#include <granite-7/granite-7.h>
#endif /* USE_GRANITE */
#include <glib/gi18n.h>

#include "louper-common.h"
#include "louper-convert.h"
#include "louper-main-window.h"
#include "louper-util.h"

struct _LouperApplication {
    AdwApplication          parent_instance;

    LouperMainWindow       *window;
    GSettings              *settings;
    AdwStyleManager        *style_manager;
};

G_DEFINE_FINAL_TYPE (LouperApplication, louper_application, ADW_TYPE_APPLICATION)

static gboolean optval_keep_open = FALSE;
static const char *optval_text = nullptr;

static const GOptionEntry app_options[] = {
    {
        .long_name          = "keep-open",
        .short_name         = 'k',
        .flags              = G_OPTION_FLAG_NONE,
        .arg                = G_OPTION_ARG_NONE,
        .arg_data           = &optval_keep_open,
        .description        = N_("Keep the app window open when unfocused"),
        .arg_description    = nullptr,
    },
    {
        .long_name          = "text",
        .short_name         = 't',
        .flags              = G_OPTION_FLAG_NONE,
        .arg                = G_OPTION_ARG_STRING,
        .arg_data           = &optval_text,
        .description        = N_("The text to zoom in; the clipboard is used if none specified"),
        .arg_description    = N_("TEXT"),
    },
    { nullptr }
};

static void
on_about_activate (GSimpleAction *action,
                   GVariant      *parameter,
                   void          *user_data)
{
    LouperApplication *self = LOUPER_APPLICATION (user_data);
    AdwDialog *about_dialog;
    // List of maintainers
    const char *developers[] = {
        "Ryo Nakano <ryonakaknock3@gmail.com>",
        nullptr
    };
    // List of icon authors
    const char *artists[] = {
        "hanaral https://github.com/hanaral",
        nullptr
    };

    about_dialog = adw_about_dialog_new_from_appdata (RESOURCE_PREFIX "/" APP_ID ".metainfo.xml", nullptr);
    adw_about_dialog_set_version (ADW_ABOUT_DIALOG (about_dialog), APP_VERSION);
    adw_about_dialog_set_copyright (ADW_ABOUT_DIALOG (about_dialog), "© 2021-2026 Ryo Nakano");
    adw_about_dialog_set_developers (ADW_ABOUT_DIALOG (about_dialog), developers);
    adw_about_dialog_set_artists (ADW_ABOUT_DIALOG (about_dialog), artists);
    ///TRANSLATORS: A newline-separated list of translators. Don't translate literally.
    ///You can optionally add your name if you want, plus you may add your email address or website.
    ///e.g.:
    ///John Doe
    ///John Doe <john-doe@example.com>
    ///John Doe https://example.com
    adw_about_dialog_set_translator_credits (ADW_ABOUT_DIALOG (about_dialog), _("translator-credits"));
    adw_dialog_present (about_dialog, GTK_WIDGET (self->window));
}

static void
on_quit_activate (GSimpleAction *action,
                  GVariant      *parameter,
                  void          *user_data)
{
    LouperApplication *self = LOUPER_APPLICATION (user_data);

    if (self->window) {
        gtk_window_destroy (GTK_WINDOW (self->window));
    }
}

static const GActionEntry action_entries[] = {
    {
        .name       = "about",
        .activate   = on_about_activate,
    },
    {
        .name       = "quit",
        .activate   = on_quit_activate,
    },
};

static gboolean
gaction_state_to_adw_scheme (GBinding     *binding,
                             const GValue *gaction_state,
                             GValue       *adw_scheme,
                             void         *user_data)
{
    g_autoptr(GVariant) gaction_state_variant = nullptr;
    const char *gaction_state_str;
    AdwColorScheme adw_scheme_enum;

    gaction_state_variant = g_value_dup_variant (gaction_state);
    if (!gaction_state_variant) {
        g_warning ("Failed to g_value_dup_variant()");
        return FALSE;
    }

    gaction_state_str = g_variant_get_string (gaction_state_variant, nullptr);
    adw_scheme_enum = louper_convert_to_adw_scheme (gaction_state_str);
    g_value_set_enum (adw_scheme, adw_scheme_enum);

    return TRUE;
}

static gboolean
adw_scheme_to_gaction_state (GBinding     *binding,
                             const GValue *adw_scheme,
                             GValue       *gaction_state,
                             void         *user_data)
{
    AdwColorScheme adw_scheme_enum;
    const char *gaction_state_str;

    adw_scheme_enum = g_value_get_enum (adw_scheme);
    gaction_state_str = louper_convert_to_str_scheme (adw_scheme_enum);
    g_value_set_variant (gaction_state, g_variant_new_string (gaction_state_str));

    return TRUE;
}

static gboolean
settings_color_scheme_get_mapping (GValue   *adw_scheme,
                                   GVariant *gschema_scheme,
                                   void     *user_data)
{
    const char *gschema_scheme_str;
    AdwColorScheme adw_scheme_enum;

    gschema_scheme_str = g_variant_get_string (gschema_scheme, nullptr);
    adw_scheme_enum = louper_convert_to_adw_scheme (gschema_scheme_str);
    g_value_set_enum (adw_scheme, adw_scheme_enum);

    return TRUE;
}

static GVariant *
settings_color_scheme_set_mapping (const GValue       *adw_scheme,
                                   const GVariantType *expected_type,
                                   void               *user_data)
{
    AdwColorScheme adw_scheme_enum;
    const char *gschema_scheme_str;
    GVariant *gschema_scheme_variant;

    adw_scheme_enum = g_value_get_enum (adw_scheme);
    gschema_scheme_str = louper_convert_to_str_scheme (adw_scheme_enum);
    gschema_scheme_variant = g_variant_new_string (gschema_scheme_str);

    return gschema_scheme_variant;
}

/*
 * Makes it possible to change app style with `app.color-scheme` action
 * and remembers its preferences to app settings.
 *
 * Inspired from Rnote:
 * https://github.com/flxzt/rnote/blob/v0.9.4/crates/rnote-ui/src/app/appactions.rs#L11-L36
 * https://github.com/flxzt/rnote/blob/v0.9.4/crates/rnote-ui/src/appwindow/appsettings.rs#L14-L28
 */
static void
setup_style (LouperApplication *self)
{
    g_autoptr(GSimpleAction) style_action = nullptr;

    self->style_manager = adw_application_get_style_manager (ADW_APPLICATION (self));

    style_action = g_simple_action_new_stateful ("color-scheme",
                                                 G_VARIANT_TYPE_STRING,
                                                 g_variant_new_string (LOUPER_COLOR_SCHEME_DEFAULT));

    g_object_bind_property_full (G_OBJECT (style_action), "state",
                                 G_OBJECT (self->style_manager), "color-scheme",
                                 G_BINDING_BIDIRECTIONAL | G_BINDING_SYNC_CREATE,
                                 gaction_state_to_adw_scheme,
                                 adw_scheme_to_gaction_state,
                                 nullptr,
                                 nullptr);

    g_settings_bind_with_mapping (self->settings, "color-scheme",
                                  G_OBJECT (self->style_manager), "color-scheme",
                                  G_SETTINGS_BIND_DEFAULT,
                                  settings_color_scheme_get_mapping,
                                  settings_color_scheme_set_mapping,
                                  nullptr,
                                  nullptr);

    g_action_map_add_action (G_ACTION_MAP (self), G_ACTION (style_action));
}

static void
louper_application_activate (GApplication *application)
{
    LouperApplication *self = LOUPER_APPLICATION (application);

    if (self->window) {
        gtk_window_present (GTK_WINDOW (self->window));
        return;
    }

    self->window = louper_main_window_new ();
    louper_main_window_set_keep_open (self->window, optval_keep_open);
    louper_main_window_set_text (self->window, optval_text);
    gtk_window_set_application (GTK_WINDOW (self->window), GTK_APPLICATION (application));
    gtk_window_present (GTK_WINDOW (self->window));
}

static void
louper_application_startup (GApplication *application)
{
    LouperApplication *self = LOUPER_APPLICATION (application);

#ifdef USE_GRANITE
        // Use both compile-time and runtime conditions to:
        //
        //  * make Granite optional dependency
        //  * make sure to respect currently running DE
        if (louper_util_is_pantheon ()) {
            // Apply elementary stylesheet instead of default Adwaita stylesheet
            granite_init ();
        }
#endif /* USE_GRANITE */

    G_APPLICATION_CLASS (louper_application_parent_class)->startup (application);

    setup_style (self);
}

static void
louper_application_dispose (GObject *object)
{
    LouperApplication *self = LOUPER_APPLICATION (object);

    // self->window should be already freed

    if (self->style_manager) {
        /*
         * g_settings_bind() and its families takes a ref of the object that bind with the settings
         * and the lifecycle of the binding is tied to the object.
         * Here, however, the object (AdwApplication:style-manager) is unowned reference, thus it won't be released
         * during lifetime of the Application instance.
         * So, remove the binding manually when finalizing Application to unref the object.
         */
        g_settings_unbind (self->style_manager, "color-scheme");
        self->style_manager = nullptr;
    }

    g_clear_object (&self->settings);

    G_OBJECT_CLASS (louper_application_parent_class)->dispose (object);
}

static void
louper_application_class_init (LouperApplicationClass *klass)
{
    GApplicationClass *application_class = G_APPLICATION_CLASS (klass);
    GObjectClass *object_class = G_OBJECT_CLASS (klass);

    application_class->activate = louper_application_activate;
    application_class->startup = louper_application_startup;

    object_class->dispose = louper_application_dispose;
}

static void
louper_application_init (LouperApplication *self)
{
    const char * const app_quit_accels[] = {
        "<Control>q",
        "Escape",
        nullptr
    };

    self->settings = g_settings_new (APP_ID);
    self->window = nullptr;
    self->style_manager = nullptr;

    g_application_add_main_option_entries (G_APPLICATION (self), app_options);

    g_action_map_add_action_entries (G_ACTION_MAP (self), action_entries, G_N_ELEMENTS (action_entries), self);
    gtk_application_set_accels_for_action (GTK_APPLICATION (self), "app.quit", app_quit_accels);
}

LouperApplication *
louper_application_new (void)
{
    return g_object_new (LOUPER_TYPE_APPLICATION,
                         "application-id", APP_ID,
                         "flags", G_APPLICATION_DEFAULT_FLAGS,
                         "resource-base-path", RESOURCE_PREFIX,
                         nullptr);
}

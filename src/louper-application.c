/*
 * SPDX-License-Identifier: GPL-3.0-or-later
 * SPDX-FileCopyrightText: 2021-2026 Ryo Nakano <ryonakaknock3@gmail.com>
 */

#include "louper-application.h"

#include <adwaita.h>
#ifdef USE_GRANITE
#include <granite-7/granite-7.h>
#endif /* USE_GRANITE */
#include <glib/gi18n.h>

#include "louper-main-window.h"
#include "louper-util.h"

struct _LouperApplication {
    AdwApplication          parent_instance;

    LouperMainWindow       *window;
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
        .name       = "quit",
        .activate   = on_quit_activate,
    },
};

static void
setup_style (LouperApplication *self)
{
    // TODO: Bring the code from setup_style() in KonbuCase
    (void) self;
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

    // TODO: Bring the code to free self->style_manager from kc_application_dispose() in KonbuCase
    (void) self;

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

    self->window = nullptr;

    g_application_add_main_option_entries (G_APPLICATION (self), app_options);

    g_action_map_add_action_entries (G_ACTION_MAP (self), action_entries, G_N_ELEMENTS (action_entries), self);
    gtk_application_set_accels_for_action (GTK_APPLICATION (self), "app.quit", app_quit_accels);
}

LouperApplication *
louper_application_new (void)
{
    return g_object_new (LOUPER_TYPE_APPLICATION,
                         "application-id", "com.github.ryonakano.louper",
                         "flags", G_APPLICATION_DEFAULT_FLAGS,
                         nullptr);
}

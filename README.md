# Louper
![App window in the light mode](data/screenshots/gnome/screenshot-light.png#gh-light-mode-only)

![App window in the dark mode](data/screenshots/gnome/screenshot-dark.png#gh-dark-mode-only)

Louper is a text magnification app that helps you zoom the selected text.

Select the text you want to magnify and just launch the app! The app shows the selected text in huge size.

Other features include:

* Select some part of the magnified text and press Ctrl+C or perform secondary click to copy it
* Press Esc or Ctrl+Q to close the app

## Installation
### From Flathub or AppCenter (Recommended)
You can install Louper from Flathub:

[![Get it on Flathub](https://flathub.org/api/badge?locale=en)](https://flathub.org/apps/io.github.ryonakano.louper)

You should install Louper from AppCenter if you're on elementary OS. This build is optimized for elementary OS:

[![Get it on AppCenter](https://appcenter.elementary.io/badge.svg)](https://appcenter.elementary.io/io.github.ryonakano.louper)

### From Community Packages
Community packages maintained by volunteers are also available on some distributions:

[![Packaging status](https://repology.org/badge/vertical-allrepos/louper.svg)](https://repology.org/project/louper/versions)

### From Source Code (Flatpak)
You'll need `flatpak` and `flatpak-builder` commands installed on your system.

Run `flatpak remote-add` to add Flathub remote for dependencies:

```
flatpak remote-add --user --if-not-exists flathub https://dl.flathub.org/repo/flathub.flatpakrepo
```

To build and install, use `flatpak-builder`, then execute with `flatpak run`:

```
flatpak-builder builddir --user --install --force-clean --install-deps-from=flathub build-aux/flathub/io.github.ryonakano.louper.Devel.yml
flatpak run io.github.ryonakano.louper.Devel
```

### From Source Code (Native)
You'll need the following dependencies to build:

* blueprint-compiler
* gcc or its compatible C compiler
* libadwaita-1-dev (>= 1.8)
* libglib2.0-dev (>= 2.74)
* libgranite-7-dev (>= 7.2.0, required only when you build with `granite` feature enabled)
* libgtk-4-dev (>= 4.12)
* meson (>= 0.58.0)

Run `meson setup` to configure the build environment and run `meson compile` to build:

```bash
meson setup builddir --prefix=/usr
meson compile -C builddir
```

To install, use `meson install`, then execute with `io.github.ryonakano.louper`:

```bash
meson install -C builddir
io.github.ryonakano.louper
```

## Usage
1. Select some text
2. Launch the app. The app shows the selected text in huge size
3. Select some part of the magnified text and press `Ctrl+C` or perform secondary click to copy it
4. Press `Esc`/`Ctrl+Q` to close the app

It is recommended to assign a shortcut key to launch the app for daily use:

1. Go to **System Settings→Keyboard→Shortcuts→Custom**
2. Click the `+ Add Shortcut` button at the bottom of the right pane
3. Set `flatpak run io.github.ryonakano.louper` as a triggered command

![assign shortcut](data/assign-shortcut.png)

You can also use the following command line options:

```
-t, --text=TEXT            The text to zoom in; the clipboard is used if none specified
```

## Contributing
Thank you for getting interested in contributing to the project! We really appreciate it. 😊

### Submit Bug Reports or Feature Requests
1. [Search for existing issues](https://github.com/ryonakano/louper/issues) to check if it's a known issue.
2. [Create a new issue](https://github.com/ryonakano/louper/issues/new) if it's not reported yet.

> [!TIP]
> If you are not used to do, [this section](https://docs.elementary.io/contributor-guide/feedback/reporting-issues#creating-a-new-issue-report) is for you.

### Translate the Project
We accept translations through [Weblate](https://hosted.weblate.org/projects/rosp/louper/).

Alternatively, you can fork this repository, edit the `*.po` files directly, and submit changes through pull requests.

[![Translation status](https://hosted.weblate.org/widget/rosp/louper/multi-auto.svg)](https://hosted.weblate.org/engage/rosp/)

### Propose Code Changes
We accept changes to the source code through pull requests. Even a small typo fix is welcome.

We follow [the coding style by elementary](https://docs.elementary.io/develop/writing-apps/code-style). Try to respect them.

> [!TIP]
> Again, [the guideline by elementary](https://docs.elementary.io/contributor-guide/development/prepare-code-for-review) would be helpful here too.

## Get Support
Need help in use of the app? Refer to [the discussions page](https://github.com/ryonakano/louper/discussions) to search for existing discussions or [start a new discussion](https://github.com/ryonakano/louper/discussions/new/choose) if none is relevant.

## History
Originally designed for elementary OS as a prototype of the idea in https://github.com/elementary/wingpanel-indicator-a11y/issues/35

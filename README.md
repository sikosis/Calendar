# ![Calendar Icon](documentation/images/calendar_icon_64.png) Calendar [![platform](https://img.shields.io/badge/platform-Haiku-blue)](https://www.haiku-os.org/) ![build](https://img.shields.io/badge/build-active-brightgreen) ![license](https://img.shields.io/badge/license-MIT-blue) ![version](https://img.shields.io/badge/version-0.9.0-orange) [![hey](https://img.shields.io/badge/scripting-hey-teal)](#scripting)

Calendar is a native Haiku application to manage your appointments.

You can create, duplicate, edit and delete events, and cancel or hide them, categorise
events and show them in a day, week or month view. Calendar now has many improvements,
including a Deskbar replicant icon showing the current date, hey scripting support and
the Events menu provides Calendar's own scheduled task launcher. A configurable year
progress bar below the month calendar shows how much of the current year has elapsed.
An optional life progress bar can estimate progress from a birth year and expected age.
Calendar also includes coloured post-it notes. The Notes manager can create, edit,
delete, display, print and export notes as ZIP archives. Displayed notes include a
Haiku replicant handle so they can be dragged onto the Desktop and remain there when
Calendar is closed. Enable **Show replicants** from Deskbar when the handle is hidden.

![screenshot](documentation/images/main_window.png)

---

This project was originally written by a dedicated team of talented coders who laid a strong and thoughtful foundation. Over time, however, the code fell dormant — left unmaintained, its dependencies stale and its tooling obsolete. Rather than start over, I have brought new life to the project: modernizing the existing base, reviving its momentum, and extending the application toward its original promise. The goal is simple: to make it the best app on Haiku. Credit to the original authors, whose work this builds directly upon.

 **The goal is simple:** to make it the best Calendar app on Haiku.

Credit to the original authors, whose work this builds directly upon.


>Sikosis · **Maintainer** · [GitHub](https://github.com/sikosis)

---

## Building on 32-bit Haiku

> [!IMPORTANT]
> When building on 32-bit Haiku, you must change the build environment to use `gcc11` with `setarch x86` **before** invoking `make`.

---

## Build

From the repository root on Haiku, run `make`. The Calendar executable is
written to the root-level `objects.*` directory.
If your checkout is nested under a parent folder such as `~/calendar`, run
`make -C Calendar` from that parent folder.

To regenerate and bind translations, run these from the same directory:

```sh
make catkeys
make bindcatalogs
```

---

## Tests

```sh
cd tests
make test
```

---

## Package

On Haiku, build and test an installable package from the repository root:

```sh
make hpkg
```

This delegates to `packaging/build-hpkg.sh`, which runs the portable tests,
uses the same build outputs as `make`, and binds translations into the packaged
copy of Calendar. It reuses an up-to-date build or compiles any changes before
creating the package. After a successful build, `make hpkg` publishes the new
package via `umami publish` when `umami` is available in `PATH`. Run
`packaging/build-hpkg.sh` directly to build without publishing.

The package is written to:

```
packages/hcalendar-0.9.0-2-<architecture>.hpkg
```

Install it with `pkgman`, substituting the generated filename:

```sh
pkgman install ./packages/hcalendar-0.9.0-2-x86_64.hpkg
```

This standalone edition uses the package name `hcalendar` and the
application signature `application/x-vnd.hcalendar`. It conflicts with
the older HaikuPorts `calendar` package because both install `/apps/Calendar`.
On the first installation, `pkgman` will offer to remove the older package.
Calendar's settings directory is unchanged, so existing events, categories,
tasks and preferences are retained.

Before installing over an existing build, use **Quit** from Calendar's App menu
or **Quit Calendar** from its Deskbar menu so packagefs can unload the replicant
and replace the application. **Close** leaves the Deskbar calendar running.

Calendar stores and launches scheduled tasks itself. Its persistent Deskbar
replicant checks tasks once per minute, including while the main window is
closed.

For a secondary 32-bit build on 64-bit Haiku, run:

```sh
setarch x86 make hpkg
```

> [!WARNING]
> The builder does not overwrite an existing package of the same version and revision. Move the existing package aside or increase the package revision before rebuilding it.

---

## Scripting

Calendar supports Haiku scripting through `hey`. Use `hey Calendar GETSUITES` to inspect the complete vocabulary.

| Action | Example |
|--------|---------|
| Get version | `hey Calendar GET Version` |
| Get date | `hey Calendar GET SelectedDate` |
| Set date | `hey Calendar SET SelectedDate TO "2026-10-15"` |
| Get view | `hey Calendar GET View` |
| Set view | `hey Calendar SET View TO week` |
| Jump to today | `hey Calendar DO Today` |
| New event | `hey Calendar DO NewEvent` |
| Manage categories | `hey Calendar DO ManageCategories` |
| New note | `hey Calendar DO NewNote` |
| Manage notes | `hey Calendar DO ManageNotes` |

---

## 📚 Documentation

For more information, please see the [Calendar documentation](documentation/Documentation.html).

---


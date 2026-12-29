# Upcoming Changes

# Version 1.26.0

Add flag `--pass-no-echo` to disabling echo of "\*" when password is inputted.

Update bundled dependencies:

 - fontconfig 2.18.4 -> 2.19.0

# Version 1.25.2

Update bundled dependencies:

 - libxkbcommon 1.13.2 -> 1.13.3

# Version 1.25.1

Fix comment documenting flags used in Args class.

Minor refactorings related to `--cache-password` behavior.

When reconnecting and re-showing the password-prompt, add a timeout (default 1
minute). If the timeout is reached, the program stops.

If `--pfile=...` fails to auth, then stop the program after 1 second.

On auth-failure, if the program stops, then return non-zero error condition.
Normally closing the program after auth should result in the program returning
zero for success. Return non-zero if all reconnect attempts fail.

# Version 1.25.0

Fix bundled build if host did not have expat installed (build should now just
build the downloaded expat and use it where necessary).

Add arg `--cache-password` and update man page with details about it.

Update bundled dependencies:

 - libffi 3.8.2 -> 3.8.3

# Version 1.24.22

Fix build if project was not cloned from git repository (CMake files, minor
source changes).

Update bundled dependencies:

 - libffi 3.8.1 -> 3.8.2

# Version 1.24.21

Update bundled dependencies:

 - expat 2.10.0 -> 2.11.0

# Version 1.24.20

Update bundled dependencies:

 - fontconfig 2.18.3 -> 2.18.4
 - harfbuzz 15.1.0 -> 15.2.0

# Version 1.24.19

Update bundled dependencies:

 - libffi 3.8.0 -> 3.8.1

Minor fixes to CMakeLists.txt .

# Version 1.24.18

Refactor bundled/CMakeLists.txt to be more manageable.

Update bundled dependencies:

 - zlib 1.3.2 -> 1.4

# Version 1.24.17

Refactor how `--version` is handled.

# Version 1.24.16

Update bundled deps:

 - expat 2.9.0 -> 2.10.0
 - harfbuzz 15.0.0 -> 15.1.0

# Version 1.24.15

Update bundled deps:

 - harfbuzz 14.6.0 -> 15.0.0

# Version 1.24.14

Update Makefile for dep raylib 6.2 .

Update bundled deps:

 - brotli 1.2.0 -> 1.2.1
 - libx11 1.8.13 -> 1.8.14
 - libXi 1.8.3 -> 1.8.4
 - libXrender 0.9.12 -> 0.9.13

# Version 1.24.13

Fix bundled build for AArch64.

# Version 1.24.12

Update bundled dependencies:

 - raylib 6.0 -> 6.2

# Version 1.24.11

Update bundled dependencies:

 - freetype 2.14.3 -> 2.15.0

# Version 1.24.10

Change bundled build to use `meson` instead of `cmake` to build dependency
`harfbuzz`.

Update bundled dependencies:

 - expat 2.8.5 -> 2.9.0
 - harfbuzz 14.5.1 -> 14.6.0
 - xorgproto 2025.1 -> 2026.1

# Version 1.24.9

Update bundled dependencies:

 - harfbuzz 14.5.0 -> 14.5.1
 - libpng 1.6.58 -> 1.6.59

# Version 1.24.8

Update bundled dependencies:

 - expat 2.8.4 -> 2.8.5

# Version 1.24.7

Update bundled dependencies:

 - harfbuzz 14.4.0 -> 14.5.0
 - gzip 1.14 -> 1.15

Minor refactoring to bundled/CMakeLists.txt for better log output when verifying
sha256sums.

Note that there was a patch included to fix gzip 1.15 build on aarch64.  
[More details here.](https://lists.gnu.org/archive/html/bug-gzip/2026-09/msg00031.html)

# Verison 1.24.6

Update bundled dependencies:

 - expat 2.8.3 -> 2.8.4
 - libxml2 2.15.3 -> 2.15.4

# Verison 1.24.5

Update bundled dependencies:

 - harfbuzz 14.3.1 -> 14.4.0

# Version 1.24.4

Update bundled dependencies:

 - harfbuzz 14.3.0 -> 14.3.1
 - expat 2.8.2 -> 2.8.3

# Version 1.24.3

Update bundled dependencies:

 - libffi 3.7.1 -> 3.8.0
 - fontconfig 2.18.2 -> 2.18.3

# Version 1.24.2

Update bundled dependencies:

 - glfw 3.4 -> 3.5.1
 - harfbuzz 14.2.1 -> 14.3.0

Update third\_party/bundled\_list.txt

# Version 1.24.1

Update README.txt with new options.

Update man page with new options.

Update bundled dependencies:

 - fontconfig 2.18.1 -> 2.18.2
 - libffi 3.6.0 -> 3.7.1
 - wayland 1.25.0 -> 1.26.0

# Version 1.24.0

Implement args:

    --align-album-art-top
    --align-album-art-bottom

# Version 1.23.5

Update bundled dependencies:

 - expat 2.8.1 -> 2.8.2

# Version 1.23.4

Refactor how MPDDisplay was stored in the main function.

When prompting for host-addr/socket-path, arrow up/down will wrap around in
either direction now.

Refactoring of draw function drawing host-addr/socket-path prompting.

Cleanup debug prints in `mpd_client.cc`.

Refactor reconnection-attempt count such that it resets after a successful
connection.

Minor refactoring of `mpd_client.h` (reordering member variables).

# Version 1.23.3

Fix change for one of the previous bug-fixing changes.

# Version 1.23.2

Minor bug-fixing changes to keep program behavior as intended.

# Version 1.23.1

Fix `bundled` build (added `host_prompt.cc` to sources).

Update man page about `--pprompt`.

# Version 1.23.0

Make `--pprompt` the default behavior.

Improved binary data handling by avoiding a busy-wait using a 1-ms sleep.

If `mpd_info_screen2` is called without `--host=...` or `--host-socket=...`,
it will now prompt for the address or socket-path.

# Version 1.22.3

Update bundled dependencies:

 - libffi 3.5.2 -> 3.6.0

# Version 1.22.2

More robust handling of fetching album-art, and restored binary data size per
request to 1MiB - 100 Bytes (for keeping fast-fetching of album art).

# Version 1.22.1

Update man page about `--host-socket=<path>`.

Attempt to fix album-art-load-failure by reducing the amount of data sent by
the server for binary data to 32KiB (from roughly 1MiB - 100 Bytes).

# Version 1.22.0

Add capability to connect to mpd via socket with: `--host-socket=<path>`.

# Version 1.21.7

Update bundled dependencies:

 - wayland-protocols 1.48 -> 1.49

# Version 1.21.6

Fix bundled cross-compiling by not building "tools" in dependency `xkbcommon`.

Update bundled dependencies:

 - fontconfig 2.18.0 -> 2.18.1
 - harfbuzz 14.2.0 -> 14.2.1

# Version 1.21.5

Update bundled dependencies:

 - xkbcommon 1.13.1 -> 1.13.2

# Version 1.21.4

Update bundled dependencies:

 - fontconfig 2.17.1 -> 2.18.0

# Version 1.21.3

Update bundled dependencies:

 - libXi 1.8.2 -> 1.8.3

# Version 1.21.2

Fixed ipv4 handling on big-endian systems.  
Also fixed `unittests` for big-endian systems.

# Version 1.21.1

Update bundled dependencies:

 - expat 2.8.0 -> 2.8.1

# Version 1.21

Update dependency Raylib to 6.0 .

Update bundled dependencies:

 - expat 2.7.5 -> 2.8.0

# Version 1.20.3

Update bundled dependencies:

 - harfbuzz 14.1.0 -> 14.2.0

# Version 1.20.2

Update bundled dependencies:

 - libpng 1.6.57 -> 1.6.58

# Version 1.20.1

Update bundled dependencies:

 - libxml2 2.15.2 -> 2.15.3

# Version 1.20

Implement options `--y-offset-top=...` and `--y-offset-bottom=...`.

The "top" variant aligns the text to the top of the screen with an offset.

The "bottom" variant is the same as the default behavior if the value given is
0 . Otherwise, the text is offset from the bottom of the screen.

# Version 1.19.5

Update bundled dependencies:

 - libpng 1.6.56 -> 1.6.57

# Version 1.19.4

Update bundled dependencies:

 - harfbuzz 14.0.0 -> 14.1.0

# Version 1.19.3

Update bundled dependencies:

 - harfbuzz 13.2.1 -> 14.0.0
 - wayland-protocols 1.47 -> 1.48

# Version 1.19.2

Update bundled dependencies:

 - libpng 1.6.55 -> 1.6.56

# Version 1.19.1

Update bundled dependencies:

 - libexpat 2.7.4 -> 2.7.5
 - libfreetype 2.14.2 -> 2.14.3
 - harfbuzz 13.1.1 -> 13.2.1
 - wayland 1.24.0 -> 1.25.0

# Version 1.19

Implement `--scale-text-by-width`, `--scale-text-by-height`,
`--scale-text-by-wh-min`, and `--scale-text-by-wh-max`.  
Note that by default, `--scale-text-by-width` is in effect.

# Version 1.18.2

Attempt fix of failing to load an album art image for the currently playing
song. On failure, `mpd_info_screen2` will attempt to reload the album art from
MPD up to 5 times. If it still fails to load, the album art will no longer be
loaded again for the current song. When the next song plays, `mpd_info_screen2`
should re-attempt to load the album art image.

The unit test should now successfully build for arm 32-bit targets by
explicitly linking against `atomic`.

# Version 1.18.1

Actually fix setting of the executable when building from a directory outside
of the source directory with CMake. (The previous version only fixed this with
the standard CMakeLists.txt but not the bundled/CMakeLists.txt .)

# Version 1.18

Fix drawing of certain texts based on background color. This should fix problems
like the `--prompt` text not being visible.

Fix setting the version of the executable when building from a directory outside
of the source directory with CMake.

Impl `--text-fg-color` and `--text-bg-color`.

# Version 1.17.1

Fix other informational text to be black if `--background-color=...` value is
greater than 0.5 .

# Version 1.17

Add `--background-color=<value>` that takes a value between 0.0 and 1.0 to
determine the background color (between black and white).

# Version 1.16

Add `--h-toggles-text` option to change the behavior of the "H" key. Check the
README.txt and/or man page for more details.

# Version 1.15.2

Minor tweaks to album-art-fetching code to more robustly handle error during
fetching.

# Version 1.15.1

Update bundled dependencies:

 - libxml2 (2.15.1 -> 2.15.2)
 - harfbuzz (12.3.2 -> 13.0.1)

# Version 1.15

Refactor how font searching is handled when a default font is specified, such
that the default font is preferred if it is one of the eligible fonts for a
line of text.

In other words, if a default font is set, then it is used most of the time even
for non-ascii text (as long as the default font can render all characters in
the text).

Note that `--force-default-font-ascii` will not be removed because `font_config`
usually returns paths to fonts with absolute paths, but a user can specify a
font with `--default-font-filename=<filename>` with a relative path.

# Version 1.14.2

Update bundled dependency freetype to 2.14.2 .

Minor tweak to bundled CMakeLists.txt .

# Version 1.14.1

Minor fixes/refactorings.

# Version 1.14

More robust handling of when a font is not found for the text to be displayed.

Reconnect on a 5 second interval if connection to MPD is lost. Up to 5
reconnection attempts are made, after which the program stops if reconnection
fails.

Add font-name whitelisting via args.

# Version 1.13

Minor fixes/refactorings.

On failure to find appropriate font for text, default to Raylib's default font.

# Version 1.12

Fix bundled build on systems without `bison` installed.

# Version 1.11

Minor refactorings/improvements.

Create bundled build in `bundled/CMakeLists.txt`. Should support cross
compilation (see the README).

Minor refactoring to `CMakeLists.txt`.

# Version 1.10

Implement `--remaining-font-scale-factor=<factor>` which only affects the
remaining time text (remaining time and elapsed percentage). This option has
precedence over `--font-scale-factor=<factor>`.

Fix bad spacing between texts (cleanly displaying each text such that there are
no gaps between them).

# Version 1.9

Implement `--font-scale-factor=<factor>`, and add man page entry for it.

Implement `--align-album-art-left` and `--align-album-art-right`, and add man
page entries for them.

# Version 1.8

Add `--align-text-right`.

Minor fixes/refactorings.

# Version 1.7.1

Fix linking order in Makefile.

# Version 1.7

Use `git describe --long --tags` to set the "version string".

Refactor `src/print_helper.h`: remove unnecessary functions.

Attempt to fix ipv4 address parsing for big-endian systems.

Removed some unnecessary commented out code.

# Version 1.6.2

Minor refactorings:

 - More robust setting faster FPS when `--pprompt` is prompted.
 - Change some literals in the code to constants (usually in src/constants.h).
 - Remove some unnecessary commented out code in `src/mpd_display.cc`
 - Remove some debug prints related to font/text loading.

# Version 1.6.1

Fix `mpd_info_screen2` not returning success when using `--version`.

# Version 1.6

Added `FORCE_DEBUG_FLAG` for Makefile and CMakeLists.txt:

Define `FORCE_DEBUG_FLAG` before using the Makefile to force the compiler to
use the `-g` flag.

Use `-DFORCE_DEBUG_FLAG=On` when using CMake to force the compiler to use the
`-g` flag.

Note that the `-g` flag adds debugging symbols to the output binary.

Actually implement `--no-scale-fill`.

Add `--version`.

Create "man page" for `mpd_info_screen2`.

# Version 1.5.4

The changes in this version mostly increase the efficiency of
`mpd_info_screen2`:

Avoid re-usage of MeasureTextEx (provided by Raylib) where possible to increase
efficiency.

Use cached texts instead of MPDClient's current texts when using MeasureTextEx.

# Version 1.5.3

Attempt to fix text rendering bug where some characters in the display text
don't display properly.

# Version 1.5.2

Switch from using `#include <print>` directly to `PrintHelper` for platforms
that have a version of a C++ compiler that doesn't support C++23.  
It is expected to have support for C++20.

Fixes to Makefile to support builds on other systems.

Add a Github workflow that automatically runs the `unittest` on git-push.

# Version 1.5.1

Fix "glitching" text display on song change.

Current behavior is to keep displaying the info text, and only changing them
when the current song has changed, hopefully with a "seamless transition". This
should be done in a way to prevent any graphical issues when the current song
changes.

Fix potential crash/undefined-behavior by ensuring the rendered text's font size
never goes negative (or zero).

# Version 1.5

Add a Makefile and CMake option to build `mpd_info_screen2` with the system's
GLFW instead of building the GLFW bundled with Raylib.

When using the Makefile, define the environment variable `USE_EXTERNAL_GLFW`,
and it will build with the system's GLFW when compiling Raylib.

When using CMake, define `-DUSE_EXTERNAL_GLFW=ON`, and it will use the system's
GLFW when compiling Raylib.

# Version 1.4

Add `--remaining-force-default-raylib-font`, which forces the remaining time
text to always use the default Raylib font.

Refactoring to make `mpd_info_screen2` more efficient; Don't reload
FontConfig's configuration every load (`FcInitLoadConfigAndFonts()`), and
instead run `FcInit()` and use the default configuration loaded from it.

# Version 1.3

Fix regression where remaining-time text's background does not update with the
remaining-time text.

Patched Raylib to disable any form of "busy wait", which should significantly
increase the efficiency of the program (less CPU cycles used).

# Version 1.2

Implement `--blacklist-font-str=<string>`, which allows the user to prevent
specific fonts from being loaded. This applies to the font's filename, and the
check is case-sensitive.

Fix regression where remaining-time display "glitches" every few seconds.

# Version 1.1

Implement automatic scaling of text to window size.  
(A larger window means larger text, as long as the text is not too large.)

Fix issues with resizing font/text with robust handling.

Round floating-point values to nearest integers when positioning/drawing texts.

# Version 1.0

Initial version with the following options:

    Usage:
      --host=<ip_addr> : ip address of mpd server
      --port=<port> : port of mpd server (default 6600)
      --disable-all-text : disables showing all text
      --disable-show-title : disable showing song title
      --disable-show-artist : disable showing song artist
      --disable-show-album : disable showing song album
      --disable-show-filename : disable showing song filename
      --disable-show-remaining : disables showing remaining time
      --disable-show-percentage : disable showing song percentage
      --pprompt : prompt for password on program start
      --pfile=<filename> : get password from specified file
      --no-scale-fill : don't scale fill the album art to the window
      --log-level=<level> : set the log level (ERROR, WARNING, DEBUG, VERBOSE)
      --bg-opacity=<percentage> : set the text bg opacity by percentage (decimal point allowed)
      --default-font-filename=<font_filename> : set the default font
      --force-default-font : Only use the default font (mutually exclusive with next option)
      --force-default-font-ascii : Only use the default font for ascii text (mutually exclusive with previous option)

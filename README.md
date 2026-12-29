# Lahzeh Calendar

Lahzeh is a Linux command-line calendar for Solar Hijri, Lunar Hijri, and Gregorian dates. It displays the current date and time, converts dates between the three calendars, and lists calendar events for Iran.

![Terminal demonstration of Lahzeh displaying dates, converting calendars, and listing events](lahzeh.gif)

## Portable Linux AppImage (x86_64)

Download the AppImage and its SHA-256 checksum from [GitHub Releases](https://github.com/hsabzehmeidani/lahzeh/releases/tag/v1.6.0). In the download directory, run:

```bash
sha256sum -c Lahzeh-1.6.0-x86_64.AppImage.sha256
chmod +x Lahzeh-1.6.0-x86_64.AppImage
./Lahzeh-1.6.0-x86_64.AppImage -d -t -e
```

The launcher uses Bash and system time-zone data. If FUSE is unavailable, run `./Lahzeh-1.6.0-x86_64.AppImage --appimage-extract-and-run -d -t -e`.

## Build from source on Linux

You need Bash, GNU Make, a C compiler and development headers, and time-zone data. On Debian, Ubuntu, and Linux Mint, install them with Git to fetch the source.

```bash
sudo apt update
sudo apt install git build-essential tzdata
```

Clone the project, build it, and display today's date, time, and events.

```bash
git clone https://github.com/hsabzehmeidani/lahzeh.git
cd lahzeh
./INSTALL
./AppRun -d -t -e
```

If you received a copy of the source, open a terminal in the folder containing `Makefile` and start at `./INSTALL`. The build and launcher run as your regular user.

`./INSTALL` runs GNU Make and builds `bin/lahzeh`. You can also build with `make`. Use `AppRun` to load the bundled calendars and translations. If an extracted copy lost its executable permissions, run `chmod +x INSTALL AppRun` from the project directory and retry.

### Install for your user account

To use `lahzeh` from any working directory, install it from the project directory.

```bash
make install PREFIX="$HOME/.local"
export PATH="$HOME/.local/bin:$PATH"
lahzeh -d -t -e
```

The installed command loads events and translations from `$HOME/.local/lib/lahzeh` and works independently of the source directory. Rerun the same install command to update it. If you already have a manual `lahzeh` symlink in `$HOME/.local/bin`, remove that link before installing to the same location.

If your shell already includes `$HOME/.local/bin` in `PATH`, you can omit the `export` command. Otherwise, add that line to your shell's startup file to use the command in new terminals.

The default installation prefix is `/usr/local`. Packagers can set `DESTDIR` to stage the files without writing to that location.

## Command-line examples

```bash
./AppRun --help
./AppRun -d -e
./AppRun --timezone Europe/London -t
./AppRun --language en --dformat YYYY-MM-DD -gc 2026 03 20
./AppRun -sh 1405 01 01
./AppRun -lh 1443 12 29
```

Use `-sh`, `-lh`, or `-gc` with three integers in year, month, day order. The Gregorian example above shows `1404-12-29` in the Solar Hijri calendar. Invalid dates produce an error and a nonzero exit status. Add `-e` to include events with a date display or conversion.

### Digits and JSON output

Date inputs accept English, Persian and Arabic-Indic digits. Use `--digits fa` or `--digits en` for all three displayed dates. The default `auto` follows the language and calendar. The settings file also accepts `digits`.

```bash
./AppRun --digits fa --dformat YYYY-MM-DD -gc 2026 03 21
./AppRun --json -e -sh ۱۴۰۵ ۰۱ ۰۱
./AppRun --json -d -t
```

`--json` alone returns today's date. Each date or time request emits one JSON object per line. Dates contain numeric `year`, `month` and `day` fields under `SH`, `LH` and `GC`, plus `weekday` (Sunday 0 through Saturday 6). With `-e`, `events` contains the matching texts. Time records contain `time` and the UTC `offset`. Text formatting options only affect human-readable dates.

### Solar Hijri tools

Run these examples from the project directory after building with `make`.

| Command | Result |
| --- | --- |
| `./AppRun --month ۱۴۰۵ ۰۱` | Saturday-first month grid. Omit both values for the current month. |
| `./AppRun --year 1405` | Twelve month grids. Omit the year for the current year. |
| `./AppRun --week 1405 01 08` | Week 2. Week 1 contains Farvardin 1 and each Saturday begins a new week. Omit the date for today. |
| `./AppRun --age 1370 05 12` | Completed years as of today. A birthday on Esfand 30 advances on Farvardin 1 in common years. |
| `./AppRun --diff 1403 12 29 1404 01 01` | Absolute distance in days (2 in this example). |
| `./AppRun --holidays` | Dates marked as holidays in the bundled events over 365 days starting today. Includes all events on those dates. |
| `./AppRun --yesterday --tomorrow -e` | Previous and next local calendar dates with events. |
| `./AppRun --no-color -d -t` | Date and time without ANSI formatting. |

The configured time zone determines today. With `--json`, month and year queries emit one record per day, and `-e` adds events to those records. Measurements use numeric `age`, `days` or `week` fields.

## Configuration

| Setting | Default |
| --- | --- |
| Country | `IR` |
| Language | `fa` |
| Encoding | `UTF-8` |
| Time zone | `Asia/Tehran` |
| Date format | `WWWW DD MMMM YYYY` |

The project includes Persian and Arabic translation catalogs. Calendar name translations depend on the locales available on the system. On Debian-based systems, install the `locales` package and run `sudo dpkg-reconfigure locales` if you want to enable `fa_IR.UTF-8` or `ar_IQ.UTF-8`. You can build and run Lahzeh without generating these locales.

Pass a settings file with `--config FILE`. See the [sample settings file](res/config-startup-file) for the available keys. Blank lines and lines beginning with `#` are ignored. Settings are applied in command-line order, so an option after a settings file can override a value from that file. If you run `bin/lahzeh` directly from another working directory, pass `--path` with the directory that contains `res/`.

## Calendar coverage

- Solar Hijri and Lunar Hijri conversion inputs accept years 1–1500. Gregorian inputs accept years 1–2100. A converted date can fall outside those input ranges.
- The Solar Hijri calculation uses the project's leap-year table. Its Nowruz dates agree with [Borkowski's model](https://www.astro.uni.torun.pl/~kb/Papers/EMP/PersianC-EMP.htm) from 1145 through 1500 SH. For earlier years the two methods differ by a day at 19 year starts. Historical conversions depend on the model.
- For Iran, Lahzeh uses the bundled crescent-based Lunar Hijri month lengths for years 1421–1448 AH and calculates other years arithmetically. Dates outside that table can differ from Iranian crescent observations and official calendars. Other country settings use arithmetic Lunar Hijri dates throughout.
- Dates before the Solar Hijri or Lunar Hijri epoch use a negative day offset from the first day of that calendar.

The Iranian lunar table was checked against [Persian Calendar month lengths](https://github.com/persian-calendar/calendar/blob/122cc15fdfe7f28b56c83f05faab577b8f257cf4/src/commonMain/kotlin/io/github/persiancalendar/calendar/islamic/IranianIslamicDateConverter.kt). Month starts were cross-checked against [Qamari](https://github.com/roozbehp/qamari/blob/575d275ef169c0a18012506d473ba1008a1c10d0/consolidated.txt) where available through Shawwal 1447. The regression suite checks holiday dates against the official calendars for [1404](https://kargozin.com/wp-content/uploads/2025/03/Calendar-1404.pdf) and [1405](https://www.avazehgostar.com/file/pdf/calendar_1405). Future lunar dates are projections.

## Persian desktop calendar (GTK 4 preview)

The desktop preview bundles [Vazirmatn 33.003](https://github.com/rastikerdar/vazirmatn/releases/tag/v33.003) under the [SIL Open Font License](res/fonts/OFL.txt). It loads the font for this process only.

The optional desktop app shows a Saturday-first Solar Hijri grid and the selected day's Gregorian date, Iranian lunar date and events. Today follows Asia/Tehran. On Ubuntu 24.04 or Linux Mint 22, install the GUI build dependencies and run from the project root.

```bash
sudo apt install build-essential pkg-config libgtk-4-dev libfontconfig1-dev tzdata
make gui
./bin/lahzeh-gtk
```

Select a day to view its events. Click the month heading to choose a month and year, or use Page Up and Page Down to move by one month. Home returns to today. A dot marks events and red marks Fridays and holidays.

To install the desktop launcher, run `make install-gui PREFIX="$HOME/.local"` with `$HOME/.local/bin` in your desktop session's PATH. The GTK build is separate from the command-line AppImage.

## Using liblahzeh (1.7.0 development branch)

Run `make lib` to build `bin/liblahzeh.a` and `bin/liblahzeh.so.1` with its linker symlink. Install the libraries and [public C header](src/liblahzeh.h) with `make install-lib PREFIX="$HOME/.local"`. The CLI and AppImage link the calendar core statically.

Save this example as `example.c` and run `cc -Isrc example.c bin/liblahzeh.a -o example` from the project root.

```c
#include <liblahzeh.h>
#include <stdio.h>

int main(void)
{
    struct lahzeh_date input = { 1405, 1, 1, 0 };
    struct lahzeh_date dates[LAHZEH_CALENDAR_COUNT];
    if (!lahzeh_convert(LAHZEH_SOLAR, LAHZEH_IRAN, input, dates))
        return 1;
    struct lahzeh_date g = dates[LAHZEH_GREGORIAN];
    printf("%04d-%02d-%02d\n", g.year, g.month, g.day);
    return 0;
}
```

The result is `2026-03-21`. The `week` field is the weekday (Sunday = 0). Use `lahzeh_month_length` to validate a year and month or size a calendar grid. It returns zero for invalid arguments. Each call selects `LAHZEH_IRAN` or `LAHZEH_ARITHMETIC` independently. The library needs no resource directory, clock or locale configuration. See [calendar coverage](#calendar-coverage) for date ranges and epoch behavior.

## Development

The root Makefile builds the C sources in `src/`. Bundled event and translation data live in `res/`, and regression tests live in `tests/`. Build outputs go under `bin/`.

### VS Code or Cursor

1. Open the project folder in the editor. It should contain `Makefile` and `.vscode/`.
2. Install the recommended [clangd](https://open-vsx.org/extension/llvm-vs-code-extensions/vscode-clangd) and [CodeLLDB](https://open-vsx.org/extension/vadimcn/vscode-lldb) extensions. If the editor asks for a clangd executable, install it with the extension or your distribution's package manager. On Debian-based systems, use `sudo apt install clangd python3`. Python 3 is needed to run tests.
3. Press **Ctrl+Shift+B** to build the debug executable, or use **Terminal > Run Task** to select **Lahzeh: Run**, **Lahzeh: Test**, or **Lahzeh: Build release**.
4. Set a breakpoint in a C file. In **Run and Debug**, select **Lahzeh: Debug calendar display** or **Lahzeh: Debug date conversion**, then press **F5**. Each configuration builds the debug executable and opens it with the project resources available. To debug a different command, edit its `args` in [launch.json](.vscode/launch.json).

clangd reads [compile_flags.txt](compile_flags.txt) for the C standard and project include path. The editor uses the same Makefile as the terminal.

### Terminal workflow

```bash
make
make test
make BUILD_TYPE=debug
make BUILD_TYPE=debug test
```

The test suite covers date boundaries, conversions, invalid inputs, time zones, event lookup, and settings files. The release executable is `bin/lahzeh` and the debug executable is `bin/debug/lahzeh`. Use a separate `BUILD_DIR` when testing different compiler flags.

To update an existing translation, install GNU gettext tools, refresh the catalog, edit the corresponding `.po` file, and rebuild its runtime catalog. For Persian, run these commands from the project directory.

```bash
./res/languages/translation lahzeh fa pu
# Edit res/languages/fa/lahzeh.po
./res/languages/translation lahzeh fa mo
```

See the [changelog](CHANGELOG.md), [roadmap](TODO.md), and [license](LICENSE) for project history, planned work, and license details.

## Repository history

This repository's monthly commit sequence was reconstructed in December 2026 from the available Lahzeh source and release notes, starting with the GitHub repository's creation date on June 21, 2020. The dates organize the reconstructed snapshots and are separate from the release dates recorded in the changelog.

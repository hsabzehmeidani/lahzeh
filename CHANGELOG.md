# Changelog

Release dates use the Gregorian calendar in YYYY-MM-DD format. This project follows [Keep a Changelog](https://keepachangelog.com/en/1.0.0/) and [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## Unreleased

- Add an optional Persian GTK 4 calendar with month navigation, date equivalents and Iranian events.

- Build the calendar core as static and shared C libraries with a public API for conversions and month lengths.
- Select the Iranian or arithmetic lunar calendar per call and share the conversion code with the CLI.

## 1.6.0 (2026-12-29)

- Add Solar Hijri month and year grids, Saturday-based week numbers, age and day differences.
- Show yesterday, tomorrow and upcoming holidays. Support plain terminal output with `--no-color`.
- Reuse event data across queries and skip complete calendar cycles during conversion.

## 1.5.0 (2026-12-29)

- Speed up Solar Hijri conversions by counting earlier leap years with a binary search.

- Accept Persian and Arabic-Indic date inputs and select displayed date digits with `--digits`.
- Add JSON Lines output for dates, events and times with `--json`.
- Correct month starts in 1421–1422 AH and Shawwal 1443 in Iran and extend the month table through 1448 AH.
- Use the last day of Safar and Dhu al-Qadah for the martyrdoms of Imam Reza and Imam Javad, including 30-day months.
- Add Zoroaster’s birthday on Farvardin 6 and Father’s Day on Rajab 13.
- Run regression tests and sanitizers on pushes and pull requests.

## 1.4.0 (2026-12-29)

### Added

- Published a portable Linux x86_64 AppImage with bundled events and translations.
- Added a root Makefile and calendar regression tests.
- Added a standalone installation target that includes the launcher, event files, translations, and sample configuration.

### Fixed

- Corrected conversion of the final day of a year in all three calendars.
- Use arithmetic Lunar Hijri dates safely outside the Iranian crescent table.
- Reject invalid dates and missing or oversized option values with a nonzero exit status.
- Read the current date and time from the same clock reading.
- Build with modern GCC defaults and report missing executables and build failures.

### Changed

- Translated the project documentation into English.
- Track source and header dependencies for incremental builds.
- Replaced legacy IDE project files with shared build, test, and debug configurations for VS Code and Cursor.
- Reduce the size of the terminal demo while preserving its frames and timing.
- Use Gregorian dates for the release history and refresh the translation template.
- Remove unused calendar helpers and format date output without allocating memory.

## 1.3.1 (2021-05-17)

### Added

- Detect the program and resource paths when displaying events.
- Updated the Iranian crescent-based Lunar Hijri month-length table.

### Changed

- Made minor improvements.

## 1.3.0 (2020-06-30)

### Added

- Convert Iranian crescent-based Lunar Hijri dates to day counts.

### Changed

- Improved the images and made minor updates.

## 1.2.0 (2020-06-24)

### Added

- Validate Iranian crescent-based Lunar Hijri dates.

### Changed

- Updated project content and made minor improvements.

## 1.1.0 (2020-06-23)

### Added

- Display Iranian crescent-based Lunar Hijri dates.
- Support translations of Gregorian month and weekday names.

### Changed

- Updated event files and made minor improvements.

## 1.0.0 (2020-06-19)

### Added

- Display and convert Solar Hijri, arithmetic Lunar Hijri, and Gregorian dates.
- Validate dates and represent days before the Solar Hijri and Lunar Hijri epochs.
- Display country-specific events, with data for Iran.
- Translate weekday and month names for supported locales, including Persian and Arabic.
- Display the time in a configurable time zone.
- Configure the program through build-time defaults, command-line options, or settings files.

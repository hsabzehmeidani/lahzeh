# Roadmap

## Next

- [ ] Verify 1448 AH month starts against Iranian observations as they become available.
- [ ] Verify the build from a clean checkout before tagging the next release.

## Later

- [ ] Evaluate improvements to the Solar Hijri leap-year calculation. Compare any proposed change against reference dates before replacing the current table.

## Completed

- [x] Run regression and sanitizer tests on pushes and pull requests.
- [x] Extend the Iranian lunar calendar through 1448 AH and test the transition.

- [x] Record the source, documentation, and regression tests in Git.
- [x] Display and convert Solar Hijri, Lunar Hijri, and Gregorian dates.
- [x] Validate conversion inputs and represent dates before a calendar's epoch.
- [x] Support crescent-based Lunar Hijri dates for Iran and arithmetic dates outside the bundled table.
- [x] Display events from the bundled Iranian calendars.
- [x] Support Persian and Arabic translation catalogs for calendar names.
- [x] Display local time in a configurable time zone.
- [x] Load settings from program defaults, command-line options, and a settings file.
- [x] Test calendar boundaries, command-line options, and resource loading.

# Roadmap

## Next

- [ ] Run the regression suite in GitHub Actions on pushes and pull requests.
- [ ] Add a sanitizer build to continuous integration.
- [ ] Compare the Iranian Lunar Hijri month starts after 1443 AH with published Iranian calendars. Document the source and verify the transition before extending the table.
- [ ] Verify the build from a clean checkout before tagging the next release.

## Later

- [ ] Evaluate improvements to the Solar Hijri leap-year calculation. Compare any proposed change against reference dates before replacing the current table.

## Completed

- [x] Record the source, documentation, and regression tests in Git.
- [x] Display and convert Solar Hijri, Lunar Hijri, and Gregorian dates.
- [x] Validate conversion inputs and represent dates before a calendar's epoch.
- [x] Support crescent-based Lunar Hijri dates for Iran and arithmetic dates outside the bundled table.
- [x] Display events from the bundled Iranian calendars.
- [x] Support Persian and Arabic translation catalogs for calendar names.
- [x] Display local time in a configurable time zone.
- [x] Load settings from program defaults, command-line options, and a settings file.
- [x] Test calendar boundaries, command-line options, and resource loading.

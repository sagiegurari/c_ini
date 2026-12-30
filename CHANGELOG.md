## CHANGELOG

### v0.1.3 (2026-12-30)

* Fix empty section header parsing, escape comment characters when writing INI text, and trim trailing whitespace before inline comments. Thanks @xzsxhcs for reporting.

### v0.1.2 (2026-12-28)

* Require CMake 3.16
* Update GitHub Actions (checkout v4, CodeQL v3, macos-26-intel)
* Fix unchecked allocations and NULL handling

### v0.1.1

* Maintenance: Update string_buffer dependency
* Added void to no arg functions
* Added static to internal functions
* Adding lint checks as part of build
* Added cargo-make makefile for simpler sharing of optional development build instructions.
* Updated header include guard macro name

### v0.1.0 (2020-12-28)

* Initial release

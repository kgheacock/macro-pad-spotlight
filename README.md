<p align="center">
  <img width="128" src="extra/macrolight.png" alt="MacroLight icon">
</p>

<h1 align="center">MacroLight</h1>

A launcher for macOS, built for use with macro-pad.

## About this fork

MacroLight is a modified version of [Vicinae](https://github.com/vicinaehq/vicinae), with changes by
[kgheacock](https://github.com/kgheacock) starting 2026-11-28. It is not affiliated with or endorsed by
the Vicinae project. Compared with Vicinae, it:

- supports macOS only
- has no browser extension, telemetry, or automatic update checks
- does not use the Vicinae Store or other Vicinae services, so the calculator has no currency conversion
- uses its own name, icon, app ID, and data folders

## Building

Requires an Apple silicon Mac, Xcode, Node.js, and Homebrew.

```sh
make mac-deps
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DBUNDLE_SOULVER_CORE=OFF
cmake --build build
```

Run `make mac-bundle` to assemble `build/bin/MacroLight.app`, or `make dmg` to build a disk image.
To sign and notarize it, set `MACROLIGHT_CODESIGN_IDENTITY` before the CMake step, and set
`MACROLIGHT_NOTARY_PROFILE` to a `notarytool` keychain profile.

SoulverCore, an optional calculator library that is not open source, is on by default.
`-DBUNDLE_SOULVER_CORE=OFF` leaves it out.

## License

MacroLight is distributed under the [GNU General Public License v3.0](LICENSE), without any warranty.
It is based on Vicinae, copyright the Vicinae contributors. Third-party components keep their own
licenses and notices.

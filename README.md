# Horizon

Where the entire experience comes together.

Horizon is the cross-platform C ABI project for the Application layer of CatalystUI. It builds on [CatalystUI Core](https://github.com/catalystui/lib-core-c).

Horizon is at version 1.0.0-alpha.1. The build scaffold and Core integration are in place; no Horizon modules or public APIs are implemented yet.

## Build

Use Git, CMake 4.3 or later, and a C/C++ toolchain for your target.

```sh
git submodule update --init --recursive
cmake --list-presets
```

Choose a configure and build preset for your toolchain. The build reuses Core targets already supplied by a parent project or fetches Core `v1.0.0-beta.5` by default. To use a compatible installed Core package, set `CATALYST_HORIZON_USE_INSTALLED_CORE=ON` and point `CMAKE_PREFIX_PATH` at that installation. A parent build may override the source revision through `CATALYST_CORE_REVISION`.

See the [documentation overview](docs/lang/en-US/index.md). Horizon is licensed under the [Apache License 2.0](LICENSE).

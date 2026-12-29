C++ cross-platform library [TransferEase][tease-repo] which provide methods to download/upload datas easily.

> [!TIP]
> Latest development/pull requests will be committed into `main` branch.  
> Each stable release have their dedicated branch:
> - `1.0.x`: branch `dev/1.0`
> - `1.1.x`: branch `dev/1.1`
> - etc...

**Table of contents :**
- [1. Library details](#1-library-details)
  - [1.1. Features](#11-features)
- [2. Requirements](#2-requirements)
  - [2.1. C++ Standards](#21-c-standards)
  - [2.2. Dependencies](#22-dependencies)
- [3. How to build](#3-how-to-build)
  - [3.1. CMake usage](#31-cmake-usage)
    - [3.1.1. Find library](#311-find-library)
    - [3.1.2. Link library](#312-link-library)
    - [3.1.3. Install library](#313-install-library)
  - [3.2. CMake options](#32-cmake-options)
  - [3.3. Run tests](#33-run-tests)
- [4. How to use](#4-how-to-use)
  - [4.1. Usage](#41-usage)
  - [4.2. Logs management](#42-logs-management)
  - [4.3. Library version](#43-library-version)
    - [4.3.1. Compatibility](#431-compatibility)
    - [4.3.2. Compilation time](#432-compilation-time)
    - [4.3.3. Runtime](#433-runtime)
- [5. Known issues](#5-known-issues)
  - [5.1. Large files](#51-large-files)
- [6. Documentation](#6-documentation)
- [7. License](#7-license)

# 1. Library details
## 1.1. Features

Available features (for each class, more details can be found in their own documentation):
- **Transfers** (`tease::TransferManager`):
  - Download or upload a list of requests (`tease::Request`) asynchronously
  - Supported protocols: **FTP**, **FTPS** (implicit), **HTTP** and **HTTPS**
  - Follow transfer via callbacks: _started_, _progress_, _completed_ and _failed_
  - Abort current transfer
  - Configure user login (only used by **FTP/FTPS**), number of trials and timeouts
  - Create missing remote directories when uploading via **FTP/FTPS** (option `OPT_FTP_CREATE_DIRS`)
- **Datas management**:
  - `tease::BytesArray`: Store transferred datas, can be loaded from a file or exported to it
  - `tease::Url`: Parse or create an URL (special characters of the path are automatically encoded)
- **Logs**: Library logs can be redirected to any logging library, see [logs management][anchor-logs] section

Features currently **not** available:
- **HTTP/HTTPS**:
  - User login is ignored
  - Response status code is not verified: a transfer is considered as _completed_ even if server replied with an error (like `404`)
  - Uploads are always performed with `PUT` method
- Transfer of large files, see [known issues][anchor-large-files] section

# 2. Requirements
## 2.1. C++ Standards

This library requires at least **C++ 17** standard (unit-tests require **C++ 20**)

## 2.2. Dependencies

Below, list of required dependencies:

| Dependencies | VCPKG package | Comments |
|:-:|:-:|:-:|
| [libcurl][libcurl-home] | `curl` | / |
| [Google Tests][gtest-repo] | `gtest` | Only needed to run unit-tests |

> Dependency manager [VCPKG][vcpkg-tutorial] is not mandatory, this is only a note to be able to list needed packages

# 3. How to build
## 3.1. CMake usage

### 3.1.1. Find library

This library can be retrieved by two ways:
- **As an embedded library**: library is put in a subdirectory of your project (like a _git submodule_ for example). In the **root** CMakeLists, add instructions :
```cmake
add_subdirectory(transferease) # Or if library is put in a folder "dependencies" : add_subdirectory(dependencies/transferease)
```

- **As an installed library**: library has been installed (see [install library][anchor-cmake-install] section). In the **application/library** CMakeLists, add instructions (`<install-dir>` must be part of `CMAKE_PREFIX_PATH`) :
```cmake
find_package(transferease)
```

### 3.1.2. Link library

Whatever the way used to retrieve the library, its target is named `transferease::transferease`. In the **application/library** CMakeLists, add instructions :
```cmake
# Link needed libraries
target_link_libraries(${PROJECT_NAME} PRIVATE transferease::transferease)
```

### 3.1.3. Install library

Installation is only performed on explicit call (see option `TEASE_INSTALL` in [CMake options][anchor-cmake-opts]) :
```shell
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
cmake --install build --config Release --prefix <install-dir>
```

> [!NOTE]
> `--config` is needed by multi-configuration generators (like _Visual Studio_), `CMAKE_BUILD_TYPE` is used by others (like _Ninja_ or _Makefiles_). Using both allow to have commands working with all generators.

Installed files are:
- `<install-dir>/bin/`: Shared library (Windows `.dll`)
- `<install-dir>/lib/`: Shared library (Linux `.so`, macOS `.dylib`), import library (Windows `.lib`) or static library (`.a`, Windows `.lib`)
- `<install-dir>/include/transferease/`: Public headers
- `<install-dir>/lib/cmake/transferease/`: CMake package files, used by `find_package()`

> [!NOTE]
> - _Debug_ binaries use a `d` suffix (example: `transfereased.dll`), so _Debug_ and _Release_ versions can be installed in the same directory (same convention than _Qt_).
> - `libcurl` binaries are not installed with the library: under **Windows**, application must deploy them.

## 3.2. CMake options

This library provide some **CMake** build options:
- `TEASE_INSTALL`: Enable install rules (`cmake --install`). Default to `ON` when library is the main project, `OFF` when used via `add_subdirectory()` (avoid to install library headers/binaries along with parent project).
- `TEASE_BUILD_TESTS`: Enable build of unit tests (require [GoogleTest][gtest-repo]). Default to `ON`.
- `TEASE_BUILD_SHARED`: Build as shared library. Default to value of `BUILD_SHARED_LIBS` if set, `ON` otherwise.

## 3.3. Run tests

```shell
cmake -B build -DCMAKE_BUILD_TYPE=Release -DTEASE_BUILD_TESTS=ON
cmake --build build --config Release
ctest --test-dir build --build-config Release --output-on-failure
```

# 4. How to use
## 4.1. Usage

Please refer to `tease::TransferManager` class documentation for more details

## 4.2. Logs management

This library use a _virtual logger_ (based on [this implementation][virtual-log-repo]) in order to let users of the library use their own log management mechanism. By default, no logs will be printed. To enable library log usage, caller must provide a class inheriting
from `tease::ILogger` interface.  
More details on how to use this log interface can be found inside [abstract logger repository][virtual-log-repo]

## 4.3. Library version
### 4.3.1. Compatibility

This library use the [PImpl Idiom][pimpl-doc-cpp] in order to preserve _ABI compatibility_ (_Qt wiki_ also have a [great tutorial on the PImpl idiom][pimpl-doc-qt]).  
So only **major** release (this project use the [semantic versioning][semver-home]) _should_ break the ABI.

### 4.3.2. Compilation time

In order to easily check at compilation time library version (to manage compatibility between multiple versions for example), macro `TEASE_VERSION_ENCODE` (defined inside _transferease_global.h_ file) can be used:
```cpp
#if TEASE_VERSION >= TEASE_VERSION_ENCODE(1,0,0)
    // Do stuff for version 1.0.0 or higher
#else
    // Do stuff for version 0.0.x
#endif
```

### 4.3.3. Runtime

Since library header used during final application build could differ from the **actual** library version, it is recommended to use the static method:
```cpp
#include "transferease/version/semver.h"

const Semver &teaseSemver = tease::Semver::getLibraryVersion();
```

# 5. Known issues
## 5.1. Large files

Currently, library store all downloaded/uploaded datas in _heap memory_, that provide us some advantages:
- For **uploaded** datas, we don't have to load data from a file (we still can) but those can also be runtime generated
- For **downloaded** datas, we can _play_ with received datas directly instead of writing them on the disk and reloading those into memory

But this behaviour also have **downsides** : since all datas are stored into _heap memory_, this could lead to issues when managing large ressources.  
Currently, only **uploaded** datas have a safeguard (when _loading data from file_) set to `1 Gigabytes (1024^3 bytes)`.

> [!WARNING]
> No safeguard currently set for **downloaded** datas !

This issue will be taken care in a future release (via _streams/chunks management_) but I can only **recommend to not use** this library for now if downloaded files can be large.

# 6. Documentation

All classes/methods has been documented with [Doxygen][doxygen-official] utility and automatically generated at [online website documentation][repo-doc-web].

> [!NOTE]
> This repository contains two kinds of documentation:
> - **Public API:** Available via [online website documentation][repo-doc-web] or locally via Doxyfile `docs/fragments/Doxyfile-public-api.in`
> - **Internal:** Available locally only via `docs/fragments/Doxyfile-internal.in`

To generate documentation locally, we can use:
```shell
# Run documentation generation
doxygen ./Doxyfile-name

# Under Windows OS, maybe doxygen is not added to the $PATH
"C:\Program Files\doxygen\bin\doxygen.exe" ./Doxyfile-name
```
> [!TIP]
> You can also load the _Doxyfile_ into _Doxywizard_ (Doxygen GUI) and run generation.

# 7. License

This library is licensed under [MIT license][repo-license-url].

<!-- Anchor of this page -->
[anchor-cmake-install]: #313-install-library
[anchor-cmake-opts]: #32-cmake-options
[anchor-large-files]: #51-large-files
[anchor-logs]: #42-logs-management

<!-- Links of this repository -->
[repo-doc-web]: https://legerch.github.io/TransferEase/
[repo-license]: LICENSE.md
[repo-license-url]: https://github.com/legerch/TransferEase/LICENSE.md

<!-- External links -->
[doxygen-official]: https://www.doxygen.nl/index.html
[gtest-repo]: https://github.com/google/googletest
[libcurl-home]: https://curl.se/libcurl/
[pimpl-doc-cpp]: https://en.cppreference.com/w/cpp/language/pimpl
[pimpl-doc-qt]: https://wiki.qt.io/D-Pointer
[semver-home]: https://semver.org
[tease-repo]: https://github.com/legerch/TransferEase
[virtual-log-repo]: https://github.com/legerch/AbstractLogger

[vcpkg-tutorial]: https://github.com/legerch/develop-memo/tree/master/Toolchains/Build%20systems/VCPKG
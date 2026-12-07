# Disk Analyzer

Disk Analyzer is a C++17 command-line tool for exploring how space is used under a directory. It recursively scans directories, totals file sizes, and prints a folder tree or a largest-items report.

## Features

- Print a directory tree with cumulative sizes.
- Sort tree entries by name or size.
- Limit the displayed tree depth.
- List the largest files found anywhere under the scanned directory.
- List the largest immediate subdirectories of the scanned directory.
- Report filesystem access and metadata errors while continuing where possible.
- Skip symbolic links rather than following them.

Sizes use binary units: bytes, KiB, MiB, GiB, and larger. Directory totals are the sum of regular-file sizes found below each directory. Symbolic links are excluded.

## Requirements

- CMake 3.17 or newer
- A C++17 compiler
- A system providing `getopt_long`

## Build

From the project directory:

```sh
cmake -S . -B build
cmake --build build
```

The executable is created at `build/DiskAnalyzer`.

## Usage

```text
DiskAnalyzer [OPTIONS] [PATH]
```

If `PATH` is omitted, Disk Analyzer scans the current working directory.

```sh
./build/DiskAnalyzer /path/to/scan
./build/DiskAnalyzer --sort=size /path/to/scan
./build/DiskAnalyzer --depth=2 /path/to/scan
./build/DiskAnalyzer --largest=10 /path/to/scan
./build/DiskAnalyzer --largest-dirs=5 /path/to/scan
./build/DiskAnalyzer --verbose /path/to/scan
./build/DiskAnalyzer --help
./build/DiskAnalyzer --version
```

`--largest=N` reports the N largest files across the full scanned tree. `--largest-dirs=N` reports the N largest direct subdirectories of the scan root. With either option, omitting `=N` lists all matching items. The two largest-items options cannot be used together. `--depth=N` applies to tree output and cannot be combined with either largest-items option.

`--sort` accepts `name` or `size` and applies to tree output. `--verbose` prints full paths in tree output.

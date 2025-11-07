# libmseed Example CMake Project

This is a minimal example project demonstrating how to use the libmseed library with CMake's `find_package()` functionality, with automatic fallback to fetch and build from GitHub if not found locally.

## Features

- Uses CMake's `find_package()` to locate local libmseed
- Automatically fetches and builds libmseed from GitHub if not found locally
- Simple example program demonstrating libmseed functionality:
  - Creating miniSEED records
  - Encoding data with Steim2 compression
  - Writing miniSEED files
  - Reading and parsing miniSEED files

## Prerequisites

- CMake 3.14 or higher
- C compiler with C99 support
- Git (for fetching libmseed from GitHub if not installed locally)

## Building

This project supports multiple ways to locate and build with libmseed:

### Option 1: Using locally installed libmseed (system-wide)

If you have libmseed installed in a standard system location (e.g., `/usr/local`):

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

### Option 2: Specify libmseed installation directory with `libmseed_ROOT`

If libmseed is installed in a custom location, set the `libmseed_ROOT` variable:

```bash
mkdir build
cd build
cmake -Dlibmseed_ROOT=/path/to/libmseed/install ..
cmake --build .
```

### Option 3: Specify custom installation path with `CMAKE_PREFIX_PATH`

Use `CMAKE_PREFIX_PATH` to specify a custom prefix where libmseed is installed:

```bash
mkdir build
cd build
cmake -DCMAKE_PREFIX_PATH=/path/to/custom/prefix ..
cmake --build .
```

This is useful when you have multiple libraries installed in a custom prefix.

### Option 4: Automatic fetch from GitHub

If libmseed is not found by any of the above methods, CMake will automatically fetch and build it from GitHub:

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

No additional configuration needed! The project will download libmseed from https://github.com/lsawade/libmseed.git and build it as part of your project.

## Running the Example

### C Example

After building, run the C example:

```bash
./build/mseed_example
```

This will:
1. Display the libmseed version
2. Create a miniSEED record with synthetic sine wave data
3. Write the record to `output.mseed` in miniSEED 2 format
4. Read the file back and display the contents
5. Print a summary of the trace list

### Python Example

Read the generated miniSEED file with ObsPy:

```bash
python read_mseed.py
```

The Python script uses uv's inline dependency feature to automatically download ObsPy if needed. No virtual environment required!

## Project Structure

```
.
├── CMakeLists.txt       # CMake configuration
├── README.md            # This file
├── read_mseed.py        # Python script to read miniSEED files with ObsPy
└── src/
    └── mseed_example.c  # Example program source
```

## miniSEED Format Compatibility

This example writes **miniSEED 2** format files for maximum compatibility with existing tools like ObsPy. The key is using the `MSF_PACKVER2` flag when calling `msr3_writemseed()`:

```c
packed_samples = msr3_writemseed(msr, "output.mseed", 1,
                                  MSF_FLUSHDATA | MSF_PACKVER2, verbose);
```

**Note:** libmseed 3.x can read and write both miniSEED 2 and miniSEED 3 formats. By default, it writes miniSEED 3 format. Use the `MSF_PACKVER2` flag to write miniSEED 2 format for compatibility with older tools.

## CMake Configuration Details

The `CMakeLists.txt` file demonstrates:

1. **find_package()**: First attempts to find libmseed using CMake's package configuration
   - Searches in standard system locations
   - Can be guided with `libmseed_ROOT` or `CMAKE_PREFIX_PATH`
2. **FetchContent**: If not found, uses CMake's FetchContent module to download and build libmseed from GitHub
3. **Target linking**: Links the example executable against the `mseed::mseed` target

## Installing libmseed Locally

To install libmseed locally for faster builds:

```bash
cd ../libmseed
mkdir build
cd build
cmake .. -DCMAKE_INSTALL_PREFIX=/usr/local
cmake --build .
sudo cmake --install .
```

After installation, this project will automatically find and use the installed version.

## License

This example is provided as a demonstration. See the libmseed repository for library licensing information.

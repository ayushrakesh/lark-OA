# Installing trezor-crypto on Windows

## Method 1: Build trezor-crypto from Source (Recommended)

### Step 1: Install Prerequisites
```cmd
# Install Visual Studio with C++ support
# Install Git for Windows
# Install CMake (add to PATH)
```

### Step 2: Clone and Build trezor-crypto
```cmd
git clone https://github.com/trezor/trezor-crypto.git
cd trezor-crypto
mkdir build
cd build
cmake .. -G "Visual Studio 16 2019" -A x64
cmake --build . --config Release
```

### Step 3: Install trezor-crypto
```cmd
# Copy headers to include directory
xcopy /E /I include ..\..\..\trezor-crypto\include

# Copy libraries to lib directory  
xcopy /E /I lib ..\..\..\trezor-crypto\lib
```

## Method 2: Use vcpkg with Custom Port

### Step 1: Create Custom Port
Create directory: `C:\dev\vcpkg\ports\trezor-crypto\`

### Step 2: Create CONTROL file
```cmd
# In C:\dev\vcpkg\ports\trezor-crypto\CONTROL
Source: trezor-crypto
Version: 2023-12-20
Description: Cryptographic library used in Trezor hardware wallets
```

### Step 3: Create portfile.cmake
```cmake
# In C:\dev\vcpkg\ports\trezor-crypto\portfile.cmake
vcpkg_from_github(
    OUT_SOURCE_PATH SOURCE_PATH
    REPO trezor/trezor-crypto
    REF master
    SHA512 0
)

vcpkg_configure_cmake(
    SOURCE_PATH ${SOURCE_PATH}
    PREFER_NINJA
)

vcpkg_install_cmake()

file(INSTALL ${SOURCE_PATH}/src DESTINATION ${CURRENT_PACKAGES_DIR}/include FILES_MATCHING PATTERN "*.h")
file(INSTALL ${SOURCE_PATH}/src DESTINATION ${CURRENT_PACKAGES_DIR}/include FILES_MATCHING PATTERN "*.c")

vcpkg_fixup_cmake_targets(CONFIG_PATH lib/cmake/trezor-crypto)

file(INSTALL ${SOURCE_PATH}/LICENSE DESTINATION ${CURRENT_PACKAGES_DIR}/share/trezor-crypto RENAME copyright)
```

### Step 4: Install via vcpkg
```cmd
vcpkg install trezor-crypto:x64-windows
```

## Method 3: Use Pre-built Binaries

### Download from GitHub Releases
1. Go to: https://github.com/trezor/trezor-crypto/releases
2. Download the latest Windows release
3. Extract to your project directory

### Or use the development build
```cmd
git clone https://github.com/trezor/trezor-crypto.git
cd trezor-crypto
# Use the source directly in your project
```

## Method 4: Integrate trezor-crypto Directly

### Step 1: Add trezor-crypto as Submodule
```cmd
git submodule add https://github.com/trezor/trezor-crypto.git server/third_party/trezor-crypto
```

### Step 2: Update CMakeLists.txt
```cmake
# Add to your CMakeLists.txt
add_subdirectory(third_party/trezor-crypto)
target_link_libraries(cot_server trezor-crypto)
```

## Recommended Approach

I recommend **Method 1** (Build from Source) because:
- It's the most reliable
- Gives you full control
- Works with your existing CMake setup

### Quick Setup Commands:
```cmd
# Clone trezor-crypto
git clone https://github.com/trezor/trezor-crypto.git

# Build it
cd trezor-crypto
mkdir build
cd build
cmake .. -G "Visual Studio 16 2019" -A x64
cmake --build . --config Release

# Copy to your project
xcopy /E /I include ..\..\..\trezor-crypto\include
xcopy /E /I lib ..\..\..\trezor-crypto\lib
```

### Update Your CMakeLists.txt:
```cmake
# Add these lines to your CMakeLists.txt
set(TREZOR_CRYPTO_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../trezor-crypto")
include_directories(${TREZOR_CRYPTO_ROOT}/include)
link_directories(${TREZOR_CRYPTO_ROOT}/lib)
target_link_libraries(cot_server trezor-crypto)
```

## Troubleshooting

### Common Issues:

1. **CMake not found:**
   - Install CMake and add to PATH
   - Or use Visual Studio's built-in CMake

2. **Visual Studio version mismatch:**
   - Use the correct generator: `-G "Visual Studio 17 2022"` for VS2022
   - Or `-G "Visual Studio 16 2019"` for VS2019

3. **Build errors:**
   - Make sure you have the latest version of trezor-crypto
   - Check that all dependencies are installed

4. **Link errors:**
   - Ensure the library path is correct
   - Check that the library was built for the correct architecture (x64)

## Next Steps

After installing trezor-crypto:

1. **Build your project:**
```cmd
cd server
mkdir build
cd build
cmake ..
cmake --build .
```

2. **Test the system:**
```cmd
# Terminal 1
cd server\build
cot_server.exe

# Terminal 2
cd client
npm start
```

The trezor-crypto library is essential for the cryptographic operations in your COT implementation, so getting it working is important for the full functionality!

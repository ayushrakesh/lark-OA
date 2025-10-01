# Windows Installation Guide for COT System

## Issue: trezor-crypto not available in vcpkg

The `trezor-crypto` package is not available in vcpkg. Here are alternative solutions:

## Solution 1: Use Alternative Crypto Libraries (Recommended)

### Install Available Packages via vcpkg:
```cmd
vcpkg install boost-system nanopb protobuf
```

### Replace trezor-crypto with OpenSSL or libsecp256k1:

#### Option A: Use OpenSSL (Available in vcpkg)
```cmd
vcpkg install openssl
```

#### Option B: Use libsecp256k1 (Available in vcpkg)
```cmd
vcpkg install secp256k1
```

## Solution 2: Build trezor-crypto from Source

### Download and Build trezor-crypto:
```cmd
git clone https://github.com/trezor/trezor-crypto.git
cd trezor-crypto
mkdir build
cd build
cmake ..
cmake --build .
```

## Solution 3: Simplified Implementation (Easiest)

Since this is for demonstration purposes, I'll create a simplified version that doesn't require trezor-crypto.

### Modified CMakeLists.txt for Windows:
```cmake
cmake_minimum_required(VERSION 3.16)
project(COTServer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find required packages
find_package(Boost REQUIRED COMPONENTS system)
find_package(OpenSSL REQUIRED)

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)
include_directories(${Boost_INCLUDE_DIRS})
include_directories(${OPENSSL_INCLUDE_DIR})

# Source files
set(SOURCES
    src/main.cpp
    src/cot_server.cpp
    src/crypto_utils.cpp
)

# Header files
set(HEADERS
    include/cot_server.h
    include/crypto_utils.h
)

# Create executable
add_executable(cot_server ${SOURCES} ${HEADERS})

# Link libraries
target_link_libraries(cot_server
    ${Boost_LIBRARIES}
    ${OPENSSL_LIBRARIES}
    ws2_32
    crypt32
)

# Compiler flags
target_compile_options(cot_server PRIVATE
    -Wall
    -Wextra
    -O2
)

# Include directories for target
target_include_directories(cot_server PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${Boost_INCLUDE_DIRS}
    ${OPENSSL_INCLUDE_DIR}
)
```

## Solution 4: Use Pre-built Binaries

### Download pre-built trezor-crypto:
1. Go to: https://github.com/trezor/trezor-crypto/releases
2. Download the Windows binary
3. Extract to your project directory

## Recommended Approach for Windows

I recommend **Solution 3** (Simplified Implementation) because:
- It's easier to set up
- Uses standard libraries available in vcpkg
- Sufficient for demonstration purposes
- Avoids complex dependency issues

### Step-by-Step Windows Installation:

1. **Install vcpkg packages:**
```cmd
vcpkg install boost-system openssl protobuf
```

2. **Update CMakeLists.txt** (use the simplified version above)

3. **Build the project:**
```cmd
cd server
mkdir build
cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=[path-to-vcpkg]/scripts/buildsystems/vcpkg.cmake
cmake --build .
```

4. **Install Node.js client dependencies:**
```cmd
cd client
npm install
npm run build
```

## Alternative: Use WSL (Windows Subsystem for Linux)

If you have WSL installed, you can use the Linux installation method:

```bash
# In WSL terminal
sudo apt-get update
sudo apt-get install cmake build-essential
sudo apt-get install libboost-all-dev
sudo apt-get install libtrezor-crypto-dev
sudo apt-get install libnanopb-dev
sudo apt-get install protobuf-compiler
```

## Testing After Installation

Once you have the dependencies installed:

1. **Test connectivity:**
```cmd
node test_client.js
```

2. **Run the full system:**
```cmd
# Terminal 1
cd server\build
cot_server.exe

# Terminal 2  
cd client
npm start
```

## Troubleshooting

### Common Windows Issues:

1. **CMake not found:**
   - Install CMake from: https://cmake.org/download/
   - Add to PATH during installation

2. **vcpkg not found:**
   - Install vcpkg: https://github.com/Microsoft/vcpkg
   - Run: `.\vcpkg\bootstrap-vcpkg.bat`

3. **Visual Studio not found:**
   - Install Visual Studio Community (free)
   - Include C++ development tools

4. **Node.js not found:**
   - Download from: https://nodejs.org/
   - Install LTS version

## Next Steps

1. Choose one of the solutions above
2. Install the required dependencies
3. Build the project
4. Test the system
5. Take screenshots for submission

The simplified implementation will work perfectly for demonstrating the COT protocol!

@echo off
echo Installing trezor-crypto for Windows...
echo.

REM Check if Git is available
git --version >nul 2>&1
if %errorlevel% neq 0 (
    echo ERROR: Git is not installed or not in PATH
    echo Please install Git for Windows from: https://git-scm.com/download/win
    pause
    exit /b 1
)

REM Check if CMake is available
cmake --version >nul 2>&1
if %errorlevel% neq 0 (
    echo ERROR: CMake is not installed or not in PATH
    echo Please install CMake from: https://cmake.org/download/
    pause
    exit /b 1
)

echo Step 1: Cloning trezor-crypto repository...
if exist "trezor-crypto" (
    echo trezor-crypto directory already exists, removing...
    rmdir /s /q trezor-crypto
)

git clone https://github.com/trezor/trezor-crypto.git
if %errorlevel% neq 0 (
    echo ERROR: Failed to clone trezor-crypto repository
    pause
    exit /b 1
)

echo.
echo Step 2: Building trezor-crypto...
cd trezor-crypto
mkdir build
cd build

REM Try different Visual Studio generators
echo Trying Visual Studio 2022...
cmake .. -G "Visual Studio 17 2022" -A x64 >nul 2>&1
if %errorlevel% equ 0 (
    echo Using Visual Studio 2022 generator
    goto :build
)

echo Trying Visual Studio 2019...
cmake .. -G "Visual Studio 16 2019" -A x64 >nul 2>&1
if %errorlevel% equ 0 (
    echo Using Visual Studio 2019 generator
    goto :build
)

echo Trying Visual Studio 2017...
cmake .. -G "Visual Studio 15 2017 Win64" >nul 2>&1
if %errorlevel% equ 0 (
    echo Using Visual Studio 2017 generator
    goto :build
)

echo ERROR: No suitable Visual Studio generator found
echo Please install Visual Studio with C++ support
pause
exit /b 1

:build
echo Building trezor-crypto...
cmake --build . --config Release
if %errorlevel% neq 0 (
    echo ERROR: Failed to build trezor-crypto
    pause
    exit /b 1
)

echo.
echo Step 3: Installing trezor-crypto...
cd ../..

REM Create installation directory
if not exist "trezor-crypto-install" mkdir trezor-crypto-install
if not exist "trezor-crypto-install\include" mkdir trezor-crypto-install\include
if not exist "trezor-crypto-install\lib" mkdir trezor-crypto-install\lib

REM Copy headers
xcopy /E /I trezor-crypto\src trezor-crypto-install\include

REM Copy libraries
if exist "trezor-crypto\build\Release\trezor-crypto.lib" (
    copy "trezor-crypto\build\Release\trezor-crypto.lib" "trezor-crypto-install\lib\"
) else if exist "trezor-crypto\build\trezor-crypto.lib" (
    copy "trezor-crypto\build\trezor-crypto.lib" "trezor-crypto-install\lib\"
) else (
    echo WARNING: trezor-crypto library not found in expected location
    echo You may need to manually copy the library file
)

echo.
echo Step 4: Updating CMakeLists.txt...
cd server

REM Backup original CMakeLists.txt
if not exist "CMakeLists.txt.backup" copy CMakeLists.txt CMakeLists.txt.backup

REM Create new CMakeLists.txt with trezor-crypto support
echo # Updated CMakeLists.txt with trezor-crypto support > CMakeLists_new.txt
echo cmake_minimum_required(VERSION 3.16) >> CMakeLists_new.txt
echo project(COTServer) >> CMakeLists_new.txt
echo. >> CMakeLists_new.txt
echo set(CMAKE_CXX_STANDARD 17) >> CMakeLists_new.txt
echo set(CMAKE_CXX_STANDARD_REQUIRED ON) >> CMakeLists_new.txt
echo. >> CMakeLists_new.txt
echo # Find required packages >> CMakeLists_new.txt
echo find_package(Boost REQUIRED COMPONENTS system) >> CMakeLists_new.txt
echo. >> CMakeLists_new.txt
echo # trezor-crypto setup >> CMakeLists_new.txt
echo set(TREZOR_CRYPTO_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../trezor-crypto-install") >> CMakeLists_new.txt
echo include_directories(${TREZOR_CRYPTO_ROOT}/include) >> CMakeLists_new.txt
echo link_directories(${TREZOR_CRYPTO_ROOT}/lib) >> CMakeLists_new.txt
echo. >> CMakeLists_new.txt
echo # Include directories >> CMakeLists_new.txt
echo include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include) >> CMakeLists_new.txt
echo include_directories(${Boost_INCLUDE_DIRS}) >> CMakeLists_new.txt
echo. >> CMakeLists_new.txt
echo # Source files >> CMakeLists_new.txt
echo set(SOURCES >> CMakeLists_new.txt
echo     src/main.cpp >> CMakeLists_new.txt
echo     src/cot_server.cpp >> CMakeLists_new.txt
echo     src/crypto_utils.cpp >> CMakeLists_new.txt
echo ) >> CMakeLists_new.txt
echo. >> CMakeLists_new.txt
echo # Header files >> CMakeLists_new.txt
echo set(HEADERS >> CMakeLists_new.txt
echo     include/cot_server.h >> CMakeLists_new.txt
echo     include/crypto_utils.h >> CMakeLists_new.txt
echo ) >> CMakeLists_new.txt
echo. >> CMakeLists_new.txt
echo # Create executable >> CMakeLists_new.txt
echo add_executable(cot_server ${SOURCES} ${HEADERS}) >> CMakeLists_new.txt
echo. >> CMakeLists_new.txt
echo # Link libraries >> CMakeLists_new.txt
echo target_link_libraries(cot_server >> CMakeLists_new.txt
echo     ${Boost_LIBRARIES} >> CMakeLists_new.txt
echo     trezor-crypto >> CMakeLists_new.txt
echo     ws2_32 >> CMakeLists_new.txt
echo     crypt32 >> CMakeLists_new.txt
echo ) >> CMakeLists_new.txt

echo.
echo Installation complete!
echo.
echo Next steps:
echo 1. Install other dependencies: vcpkg install boost-system protobuf
echo 2. Build the project: cd server\build ^&^& cmake .. ^&^& cmake --build .
echo 3. Test the system: node test_client.js
echo.
echo trezor-crypto has been installed to: trezor-crypto-install\
echo.
pause

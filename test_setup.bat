@echo off
echo === COT System Setup Test ===
echo.

REM Test 1: Check directory structure
echo 1. Checking directory structure...
if exist "server" if exist "client" if exist "proto" (
    echo    ✅ Directory structure is correct
) else (
    echo    ❌ Missing required directories
    pause
    exit /b 1
)

REM Test 2: Check C++ dependencies
echo 2. Checking C++ dependencies...
cmake --version >nul 2>&1
if %errorlevel% == 0 (
    echo    ✅ CMake found
) else (
    echo    ❌ CMake not found - please install CMake 3.16+
)

g++ --version >nul 2>&1
if %errorlevel% == 0 (
    echo    ✅ C++ compiler found
) else (
    echo    ❌ C++ compiler not found - please install Visual Studio or MinGW
)

REM Test 3: Check Node.js dependencies
echo 3. Checking Node.js dependencies...
node --version >nul 2>&1
if %errorlevel% == 0 (
    echo    ✅ Node.js found
) else (
    echo    ❌ Node.js not found - please install Node.js 16+
)

npm --version >nul 2>&1
if %errorlevel% == 0 (
    echo    ✅ npm found
) else (
    echo    ❌ npm not found - please install npm
)

REM Test 4: Check client dependencies
echo 4. Checking client dependencies...
if exist "client\node_modules" (
    echo    ✅ Client dependencies installed
) else (
    echo    ⚠️  Client dependencies not installed - run: cd client ^&^& npm install
)

REM Test 5: Check server build
echo 5. Checking server build...
if exist "server\build\cot_server.exe" (
    echo    ✅ Server is built
) else (
    echo    ⚠️  Server not built - run build commands
)

REM Test 6: Check client build
echo 6. Checking client build...
if exist "client\dist" (
    echo    ✅ Client is built
) else (
    echo    ⚠️  Client not built - run: cd client ^&^& npm run build
)

echo.
echo === Setup Test Complete ===
echo.
echo If all items show ✅, you're ready to test!
echo If any items show ❌ or ⚠️, please install the missing dependencies.
echo.
echo To run the system:
echo 1. Start server: cd server\build ^&^& cot_server.exe
echo 2. Start client: cd client ^&^& npm start
echo.
pause

#!/bin/bash

echo "=== COT System Setup Test ==="
echo ""

# Test 1: Check if we're in the right directory
echo "1. Checking directory structure..."
if [ -d "server" ] && [ -d "client" ] && [ -d "proto" ]; then
    echo "   ✅ Directory structure is correct"
else
    echo "   ❌ Missing required directories"
    exit 1
fi

# Test 2: Check C++ dependencies
echo "2. Checking C++ dependencies..."
if command -v cmake &> /dev/null; then
    echo "   ✅ CMake found: $(cmake --version | head -n1)"
else
    echo "   ❌ CMake not found - please install CMake 3.16+"
fi

if command -v g++ &> /dev/null; then
    echo "   ✅ C++ compiler found: $(g++ --version | head -n1)"
else
    echo "   ❌ C++ compiler not found - please install GCC or Clang"
fi

# Test 3: Check Node.js dependencies
echo "3. Checking Node.js dependencies..."
if command -v node &> /dev/null; then
    echo "   ✅ Node.js found: $(node --version)"
else
    echo "   ❌ Node.js not found - please install Node.js 16+"
fi

if command -v npm &> /dev/null; then
    echo "   ✅ npm found: $(npm --version)"
else
    echo "   ❌ npm not found - please install npm"
fi

# Test 4: Check if client dependencies are installed
echo "4. Checking client dependencies..."
if [ -d "client/node_modules" ]; then
    echo "   ✅ Client dependencies installed"
else
    echo "   ⚠️  Client dependencies not installed - run: cd client && npm install"
fi

# Test 5: Check if server is built
echo "5. Checking server build..."
if [ -f "server/build/cot_server" ]; then
    echo "   ✅ Server is built"
else
    echo "   ⚠️  Server not built - run: cd server && mkdir build && cd build && cmake .. && make"
fi

# Test 6: Check if client is built
echo "6. Checking client build..."
if [ -d "client/dist" ]; then
    echo "   ✅ Client is built"
else
    echo "   ⚠️  Client not built - run: cd client && npm run build"
fi

echo ""
echo "=== Setup Test Complete ==="
echo ""
echo "If all items show ✅, you're ready to test!"
echo "If any items show ❌ or ⚠️, please install the missing dependencies."
echo ""
echo "To run the system:"
echo "1. Start server: cd server/build && ./cot_server"
echo "2. Start client: cd client && npm start"
echo "Or use: ./run_demo.sh"

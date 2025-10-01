#!/bin/bash

echo "Building COT System..."

# Build C++ Server
echo "Building C++ Server..."
cd server
mkdir -p build
cd build
cmake ..
make
cd ../..

# Build Node.js Client
echo "Building Node.js Client..."
cd client
npm install
npm run build
cd ..

echo "Build complete!"
echo ""
echo "To run the system:"
echo "1. Start server: cd server/build && ./cot_server"
echo "2. Start client: cd client && npm start"

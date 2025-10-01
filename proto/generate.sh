#!/bin/bash

# Generate protocol buffer files for both C++ (nanopb) and TypeScript (protobufjs)

echo "Generating protocol buffer files..."

# Generate nanopb files for C++
echo "Generating nanopb files for C++ server..."
protoc --nanopb_out=../server/include/ cot.proto

# Generate TypeScript files for Node.js client
echo "Generating TypeScript files for Node.js client..."
protoc --ts_out=../client/src/ cot.proto

echo "Protocol buffer generation complete!"

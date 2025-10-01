#!/bin/bash

echo "Starting COT Demo..."

# Start server in background
echo "Starting COT Server..."
cd server/build
./cot_server 8080 &
SERVER_PID=$!
cd ../..

# Wait a moment for server to start
sleep 2

# Start client
echo "Starting COT Client..."
cd client
npm start
cd ..

# Clean up
echo "Stopping server..."
kill $SERVER_PID

echo "Demo complete!"

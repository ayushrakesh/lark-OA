# COT System Testing Guide

This guide provides step-by-step instructions for testing both the C++ server and Node.js client implementations.

## Prerequisites

### For C++ Server
- CMake 3.16+
- C++17 compiler (GCC, Clang, or MSVC)
- Boost libraries (system component)
- trezor-crypto library
- nanopb library
- Protocol Buffers compiler

### For Node.js Client
- Node.js 16+
- npm or yarn

## Step 1: Install Dependencies

### Install Server Dependencies

#### Ubuntu/Debian:
```bash
sudo apt-get update
sudo apt-get install cmake build-essential
sudo apt-get install libboost-all-dev
sudo apt-get install libtrezor-crypto-dev
sudo apt-get install libnanopb-dev
sudo apt-get install protobuf-compiler
```

#### macOS:
```bash
brew install cmake boost trezor-crypto nanopb protobuf
```

#### Windows (using vcpkg):
```bash
vcpkg install boost-system trezor-crypto nanopb protobuf
```

### Install Client Dependencies
```bash
cd client
npm install
```

## Step 2: Build the System

### Option A: Using Build Script
```bash
chmod +x build.sh
./build.sh
```

### Option B: Manual Build

#### Build Server:
```bash
cd server
mkdir build
cd build
cmake ..
make
cd ../..
```

#### Build Client:
```bash
cd client
npm run build
cd ..
```

## Step 3: Testing Methods

### Method 1: Automated Demo (Recommended)
```bash
chmod +x run_demo.sh
./run_demo.sh
```

This will:
1. Start the server in the background
2. Wait 2 seconds for server initialization
3. Start the client
4. Run the COT protocol
5. Display results
6. Clean up by stopping the server

### Method 2: Manual Testing

#### Terminal 1 - Start Server:
```bash
cd server/build
./cot_server 8080
```

Expected output:
```
COT Server starting on port 8080
Press Ctrl+C to stop the server
```

#### Terminal 2 - Start Client:
```bash
cd client
npm start
```

Expected output:
```
=== COT Client Starting ===
Connecting to server...
Connected to COT server
Client multiplicative share: [32-byte hex string]
Starting COT protocol...
[Protocol messages...]
=== COT Protocol Results ===
Client multiplicative share: [32-byte hex string]
Client additive share: [32-byte hex string]
Verification success: true
=== Verification ===
Protocol completed successfully!
Client disconnected
```

### Method 3: Development Testing

#### For Client Development:
```bash
cd client
npm run dev
```

This uses ts-node for direct TypeScript execution without compilation.

## Step 4: Expected Test Results

### Server Output:
```
COT Server starting on port 8080
Press Ctrl+C to stop the server
New client connected
Handling init message
Server multiplicative share: [32-byte hex string]
Handling COT message
[Multiple COT operations...]
Performing MTA protocol...
Server additive share: [32-byte hex string]
```

### Client Output:
```
=== COT Client Starting ===
Connecting to server...
Connected to COT server
Client multiplicative share: [32-byte hex string]
Starting COT protocol...
Starting COT protocol...
[Protocol steps...]
COT protocol completed
=== COT Protocol Results ===
Client multiplicative share: [32-byte hex string]
Client additive share: [32-byte hex string]
Verification success: true
=== Verification ===
Protocol completed successfully!
Client disconnected
```

## Step 5: Verification Tests

### Test 1: Basic Connectivity
1. Start server on port 8080
2. Start client
3. Verify connection established
4. Check that both parties generate multiplicative shares

### Test 2: COT Protocol
1. Verify 256 COT operations (one per bit)
2. Check that server receives client's choice bits
3. Verify encryption/decryption works
4. Confirm additive shares are calculated

### Test 3: Mathematical Verification
1. Verify: `x * y = U + V` where:
   - `x` = client's multiplicative share
   - `y` = server's multiplicative share
   - `U` = client's additive share
   - `V` = server's additive share

### Test 4: Error Handling
1. Test with invalid port
2. Test with server not running
3. Test with malformed messages
4. Verify graceful error handling

## Step 6: Debugging

### Server Debugging:
```bash
cd server/build
gdb ./cot_server
(gdb) run 8080
```

### Client Debugging:
```bash
cd client
node --inspect dist/index.js
```

### Enable Verbose Logging:
Add debug prints in the code:
- Server: `std::cout << "Debug: " << message << std::endl;`
- Client: `console.log("Debug:", message);`

## Step 7: Performance Testing

### Test with Different Bit Lengths:
Modify the bit length in client configuration:
```typescript
const config: COTConfig = {
    host: 'localhost',
    port: 8080,
    bitLength: 128  // Test with 128, 256, 512 bits
};
```

### Measure Execution Time:
Add timing measurements in both client and server code.

## Step 8: Security Testing

### Verify Cryptographic Operations:
1. Check that random numbers are properly generated
2. Verify elliptic curve operations
3. Test encryption/decryption integrity
4. Confirm oblivious transfer properties

### Network Security:
1. Test with network interruptions
2. Verify message integrity
3. Check for information leakage

## Troubleshooting

### Common Issues:

#### Server Won't Start:
- Check if port 8080 is available: `netstat -an | grep 8080`
- Verify dependencies are installed
- Check CMake configuration

#### Client Connection Failed:
- Ensure server is running
- Check host/port configuration
- Verify firewall settings

#### Build Errors:
- Update CMake to version 3.16+
- Install missing dependencies
- Check compiler compatibility

#### Runtime Errors:
- Check library paths
- Verify protobuf generation
- Review error logs

### Getting Help:
1. Check console output for error messages
2. Review the README files
3. Verify all dependencies are installed
4. Test with simplified configurations

## Success Criteria

The test is successful if:
1. ✅ Server starts without errors
2. ✅ Client connects successfully
3. ✅ Both parties generate multiplicative shares
4. ✅ COT protocol completes (256 iterations)
5. ✅ Additive shares are calculated
6. ✅ Verification passes
7. ✅ No memory leaks or crashes
8. ✅ Clean shutdown

## Next Steps

After successful testing:
1. Take screenshots of the output
2. Document any issues found
3. Optimize performance if needed
4. Add additional test cases
5. Prepare for submission

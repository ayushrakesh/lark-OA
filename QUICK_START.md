# Quick Start Guide

## 🚀 Fastest Way to Test the COT System

### Step 1: Check Your Setup
```bash
# On Linux/macOS:
chmod +x test_setup.sh
./test_setup.sh

# On Windows:
test_setup.bat
```

### Step 2: Install Dependencies (if needed)

#### For Ubuntu/Debian:
```bash
sudo apt-get install cmake build-essential libboost-all-dev libtrezor-crypto-dev libnanopb-dev protobuf-compiler
```

#### For macOS:
```bash
brew install cmake boost trezor-crypto nanopb protobuf
```

#### For Windows:
```bash
# Install Visual Studio with C++ support
# Install vcpkg and run:
vcpkg install boost-system trezor-crypto nanopb protobuf
```

### Step 3: Build Everything
```bash
# Make scripts executable (Linux/macOS)
chmod +x build.sh run_demo.sh

# Build the system
./build.sh
```

### Step 4: Test the System

#### Option A: Automated Demo (Recommended)
```bash
./run_demo.sh
```

#### Option B: Manual Testing

**Terminal 1 - Start Server:**
```bash
cd server/build
./cot_server
```

**Terminal 2 - Start Client:**
```bash
cd client
npm start
```

#### Option C: Quick Connectivity Test
```bash
# Test if server is running
node test_client.js
```

## 📋 Expected Output

### Server Output:
```
COT Server starting on port 8080
Press Ctrl+C to stop the server
New client connected
Handling init message
Server multiplicative share: a1b2c3d4e5f6...
Handling COT message
Performing MTA protocol...
Server additive share: f6e5d4c3b2a1...
```

### Client Output:
```
=== COT Client Starting ===
Connecting to server...
Connected to COT server
Client multiplicative share: 1234567890ab...
Starting COT protocol...
=== COT Protocol Results ===
Client multiplicative share: 1234567890ab...
Client additive share: fedcba098765...
Verification success: true
=== Verification ===
Protocol completed successfully!
```

## 🔧 Troubleshooting

### Server Won't Start?
- Check if port 8080 is free: `netstat -an | grep 8080`
- Install missing dependencies
- Check CMake version: `cmake --version`

### Client Can't Connect?
- Make sure server is running
- Check firewall settings
- Try different port: `node test_client.js 8081`

### Build Errors?
- Update CMake to 3.16+
- Install all required libraries
- Check compiler compatibility

## 📸 Taking Screenshots

After successful testing, take screenshots of:
1. Server startup and running
2. Client connection and protocol execution
3. Final results showing multiplicative and additive shares
4. Verification success message

Save screenshots in the `screenshots/` directory.

## ✅ Success Criteria

Your test is successful if you see:
- ✅ Server starts without errors
- ✅ Client connects successfully  
- ✅ Both parties show multiplicative shares
- ✅ COT protocol completes (256 operations)
- ✅ Both parties show additive shares
- ✅ Verification shows success
- ✅ Clean shutdown

## 🆘 Need Help?

1. Check the full `TESTING_GUIDE.md` for detailed instructions
2. Review `README.md` for implementation details
3. Verify all dependencies are installed
4. Test with simplified configurations first

## 🎯 Next Steps

After successful testing:
1. Document any issues found
2. Take required screenshots
3. Prepare the code for submission
4. Create a zip file of the entire project

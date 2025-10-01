# COT Server (C++)

This directory contains the C++ implementation of the COT (Correlated Oblivious Transfer) server.

## Dependencies

### Required Libraries
- **Boost**: For networking (boost::asio)
- **trezor-crypto**: For cryptographic operations
- **nanopb**: For protocol buffer serialization
- **CMake**: For build system

### Installation

#### Ubuntu/Debian
```bash
sudo apt-get update
sudo apt-get install cmake build-essential
sudo apt-get install libboost-all-dev
sudo apt-get install libtrezor-crypto-dev
sudo apt-get install libnanopb-dev
sudo apt-get install protobuf-compiler
```

#### macOS
```bash
brew install cmake boost trezor-crypto nanopb protobuf
```

#### Windows
- Install Visual Studio with C++ support
- Install vcpkg package manager
- Install packages: `vcpkg install boost-system trezor-crypto nanopb protobuf`

## Building

```bash
mkdir build
cd build
cmake ..
make
```

## Running

```bash
./cot_server [port]
```

Default port is 8080.

## Architecture

### Key Components

1. **COTServer**: Main server class handling connections
2. **Session**: Handles individual client connections
3. **CryptoUtils**: Cryptographic operations using trezor-crypto
4. **Protocol**: Message handling and COT implementation

### COT Implementation

The server implements the COT algorithm as specified in sections A.3.1, A.3.2, and A.3.3:

- **Base OT**: ECDH-based oblivious transfer
- **Correlated OT**: Adds correlation between messages
- **MTA Protocol**: Converts multiplicative shares to additive shares

### Security Features

- Uses secp256k1 elliptic curve
- 32-byte random number generation
- AES-256-GCM encryption
- Secure key derivation

## Configuration

The server can be configured through command line arguments:
- Port number (default: 8080)

## Logging

The server provides console output for:
- Connection events
- Protocol steps
- Cryptographic operations
- Error conditions

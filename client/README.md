# COT Client (Node.js/TypeScript)

This directory contains the Node.js/TypeScript implementation of the COT (Correlated Oblivious Transfer) client.

## Dependencies

### Required
- Node.js 16 or higher
- npm or yarn package manager

### Installation

```bash
npm install
```

## Building

```bash
npm run build
```

## Running

### Production
```bash
npm start
```

### Development
```bash
npm run dev
```

## Architecture

### Key Components

1. **COTClient**: Main client class handling server communication
2. **CryptoUtils**: Cryptographic operations using Node.js crypto module
3. **Protocol**: Message handling and COT implementation

### COT Implementation

The client implements the COT algorithm as specified in sections A.3.1, A.3.2, and A.3.3:

- **Base OT**: ECDH-based oblivious transfer
- **Correlated OT**: Adds correlation between messages
- **MTA Protocol**: Converts multiplicative shares to additive shares

### Security Features

- Uses secp256k1 elliptic curve (simplified implementation)
- 32-byte random number generation
- AES-256-GCM encryption
- Secure key derivation

## Configuration

The client can be configured in `src/index.ts`:
- Server host (default: localhost)
- Server port (default: 8080)
- Bit length (default: 256)

## Usage

```typescript
import { COTClient, COTConfig } from './cot_client';

const config: COTConfig = {
    host: 'localhost',
    port: 8080,
    bitLength: 256
};

const client = new COTClient(config);
await client.connect();
const result = await client.startCOTProtocol();
```

## Output

The client displays:
- Connection status
- Multiplicative share
- Additive share
- Verification results

## Error Handling

The client handles:
- Connection errors
- Protocol errors
- Cryptographic errors
- Message parsing errors

import { COTClient, COTConfig } from './cot_client';

async function main() {
    console.log('=== COT Client Starting ===');
    
    // Configuration
    const config: COTConfig = {
        host: 'localhost',
        port: 8080,
        bitLength: 256  // 256 bits for 32-byte numbers
    };
    
    const client = new COTClient(config);
    
    try {
        // Connect to server
        console.log('Connecting to server...');
        await client.connect();
        
        // Start COT protocol
        console.log('Starting COT protocol...');
        const result = await client.startCOTProtocol();
        
        // Display results
        console.log('\n=== COT Protocol Results ===');
        console.log('Client multiplicative share:', result.multiplicativeShare.toString('hex'));
        console.log('Client additive share:', result.additiveShare.toString('hex'));
        console.log('Verification success:', result.verificationSuccess);
        
        // Verify the protocol
        console.log('\n=== Verification ===');
        console.log('Protocol completed successfully!');
        
    } catch (error) {
        console.error('Error:', error);
    } finally {
        // Disconnect
        client.disconnect();
        console.log('Client disconnected');
    }
}

// Handle process termination
process.on('SIGINT', () => {
    console.log('\nReceived SIGINT, shutting down...');
    process.exit(0);
});

process.on('SIGTERM', () => {
    console.log('\nReceived SIGTERM, shutting down...');
    process.exit(0);
});

// Start the client
main().catch(console.error);

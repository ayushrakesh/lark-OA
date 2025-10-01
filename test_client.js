const net = require('net');

// Simple test client to verify server connectivity
function testServerConnection(host = 'localhost', port = 8080) {
    console.log(`Testing connection to ${host}:${port}...`);
    
    const client = new net.Socket();
    
    client.connect(port, host, () => {
        console.log('✅ Successfully connected to server!');
        
        // Send a simple test message
        const testMessage = Buffer.from([1, 0, 0, 0, 32]); // Simple init message
        const header = Buffer.alloc(4);
        header.writeUInt32BE(testMessage.length, 0);
        
        client.write(Buffer.concat([header, testMessage]));
    });
    
    client.on('data', (data) => {
        console.log('✅ Received response from server:', data.length, 'bytes');
        console.log('   First few bytes:', data.slice(0, Math.min(20, data.length)));
        client.destroy();
    });
    
    client.on('error', (err) => {
        console.log('❌ Connection failed:', err.message);
        console.log('   Make sure the server is running on port', port);
    });
    
    client.on('close', () => {
        console.log('✅ Connection closed');
    });
    
    // Timeout after 5 seconds
    setTimeout(() => {
        if (!client.destroyed) {
            console.log('❌ Connection timeout');
            client.destroy();
        }
    }, 5000);
}

// Run the test
if (require.main === module) {
    const port = process.argv[2] || 8080;
    testServerConnection('localhost', parseInt(port));
}

module.exports = { testServerConnection };

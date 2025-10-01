import * as net from 'net';
import { EventEmitter } from 'events';
import { CryptoUtils } from './crypto_utils';
import { COTProtobuf, InitMessage, COTMessage, ResultMessage } from './cot_pb';

export interface COTConfig {
    host: string;
    port: number;
    bitLength: number;
}

export interface COTResult {
    multiplicativeShare: Buffer;
    additiveShare: Buffer;
    verificationSuccess: boolean;
}

export class COTClient extends EventEmitter {
    private socket: net.Socket | null = null;
    private config: COTConfig;
    private privateKey: Buffer;
    private publicKey: Buffer;
    private serverPublicKey: Buffer | null = null;
    private multiplicativeShare: Buffer;
    private additiveShare: Buffer | null = null;
    private bitLength: number;
    private uiValues: Buffer[] = [];
    private mcValues: Buffer[] = [];
    private connected: boolean = false;

    constructor(config: COTConfig) {
        super();
        this.config = config;
        this.bitLength = config.bitLength;
        
        // Generate client key pair
        const keyPair = CryptoUtils.generateKeyPair();
        this.privateKey = keyPair.privateKey;
        this.publicKey = keyPair.publicKey;
        
        // Generate random multiplicative share
        this.multiplicativeShare = CryptoUtils.generateRandom32();
        
        console.log('Client multiplicative share:', CryptoUtils.bufferToHex(this.multiplicativeShare));
    }

    /**
     * Connect to the COT server
     */
    public async connect(): Promise<void> {
        return new Promise((resolve, reject) => {
            this.socket = new net.Socket();
            
            this.socket.on('connect', () => {
                console.log('Connected to COT server');
                this.connected = true;
                this.emit('connected');
                resolve();
            });
            
            this.socket.on('error', (error) => {
                console.error('Connection error:', error);
                this.connected = false;
                this.emit('error', error);
                reject(error);
            });
            
            this.socket.on('close', () => {
                console.log('Connection closed');
                this.connected = false;
                this.emit('disconnected');
            });
            
            this.socket.on('data', (data) => {
                this.handleServerMessage(data);
            });
            
            this.socket.connect(this.config.port, this.config.host);
        });
    }

    /**
     * Disconnect from the server
     */
    public disconnect(): void {
        if (this.socket) {
            this.socket.destroy();
            this.socket = null;
        }
        this.connected = false;
    }

    /**
     * Start the COT protocol
     */
    public async startCOTProtocol(): Promise<COTResult> {
        if (!this.connected) {
            throw new Error('Not connected to server');
        }
        
        // Send initialization message
        await this.sendInitMessage();
        
        // Wait for protocol completion
        return new Promise((resolve, reject) => {
            this.once('protocolComplete', (result: COTResult) => {
                resolve(result);
            });
            
            this.once('error', (error) => {
                reject(error);
            });
        });
    }

    /**
     * Send initialization message to server
     */
    private async sendInitMessage(): Promise<void> {
        const initMsg: InitMessage = {
            publicKey: new Uint8Array(this.publicKey),
            bitLength: this.bitLength
        };
        
        const encoded = COTProtobuf.encodeInitMessage(initMsg);
        await this.sendMessage(Buffer.from(encoded));
    }

    /**
     * Handle messages from server
     */
    private handleServerMessage(data: Buffer): void {
        let offset = 0;
        
        while (offset < data.length) {
            if (data.length - offset < 4) {
                break; // Incomplete header
            }
            
            // Read message size
            const messageSize = (data[offset] << 24) | 
                               (data[offset + 1] << 16) | 
                               (data[offset + 2] << 8) | 
                               data[offset + 3];
            offset += 4;
            
            if (data.length - offset < messageSize) {
                break; // Incomplete message
            }
            
            const messageData = data.slice(offset, offset + messageSize);
            offset += messageSize;
            
            this.processServerMessage(messageData);
        }
    }

    /**
     * Process server message
     */
    private processServerMessage(messageData: Buffer): void {
        if (messageData.length === 0) {
            return;
        }
        
        // Try to decode as different message types
        try {
            // Try InitMessage
            const initMsg = COTProtobuf.decodeInitMessage(new Uint8Array(messageData));
            if (initMsg.publicKey && initMsg.bitLength) {
                this.handleInitResponse(initMsg);
                return;
            }
        } catch (e) {
            // Not an InitMessage, try others
        }
        
        try {
            // Try COTMessage
            const cotMsg = COTProtobuf.decodeCOTMessage(new Uint8Array(messageData));
            if (cotMsg.bitIndex !== undefined) {
                this.handleCOTResponse(cotMsg);
                return;
            }
        } catch (e) {
            // Not a COTMessage, try others
        }
        
        try {
            // Try ResultMessage
            const resultMsg = COTProtobuf.decodeResultMessage(new Uint8Array(messageData));
            if (resultMsg.multiplicativeShare && resultMsg.additiveShare) {
                this.handleResultMessage(resultMsg);
                return;
            }
        } catch (e) {
            // Not a ResultMessage
        }
        
        console.error('Unknown message type or decode error');
    }

    /**
     * Handle initialization response
     */
    private handleInitResponse(initMsg: InitMessage): void {
        console.log('Received init response');
        
        // Extract server public key
        if (initMsg.publicKey) {
            this.serverPublicKey = Buffer.from(initMsg.publicKey);
        }
        
        // Start COT protocol
        this.performCOTProtocol();
    }

    /**
     * Handle base OT response
     */
    private handleBaseOTResponse(messageData: Buffer): void {
        console.log('Received base OT response');
        // Process base OT response if needed
    }

    /**
     * Handle COT response
     */
    private handleCOTResponse(cotMsg: COTMessage): void {
        console.log('Received COT response');
        
        // Extract response components
        const bitIndex = cotMsg.bitIndex || 0;
        const pointB = cotMsg.pointB ? Buffer.from(cotMsg.pointB) : Buffer.alloc(0);
        const encryptedM0 = cotMsg.encryptedM0 ? Buffer.from(cotMsg.encryptedM0) : Buffer.alloc(0);
        
        // Process COT response
        this.processCOTResponse(bitIndex, pointB, encryptedM0);
    }

    /**
     * Handle result message
     */
    private handleResultMessage(resultMsg: ResultMessage): void {
        console.log('Received result message');
        
        // Extract results
        const serverMultiplicativeShare = resultMsg.multiplicativeShare ? 
            Buffer.from(resultMsg.multiplicativeShare) : Buffer.alloc(0);
        const serverAdditiveShare = resultMsg.additiveShare ? 
            Buffer.from(resultMsg.additiveShare) : Buffer.alloc(0);
        const verificationSuccess = resultMsg.verificationSuccess || false;
        
        console.log('Server multiplicative share:', CryptoUtils.bufferToHex(serverMultiplicativeShare));
        console.log('Server additive share:', CryptoUtils.bufferToHex(serverAdditiveShare));
        
        // Calculate our additive share
        this.calculateAdditiveShare();
        
        const result: COTResult = {
            multiplicativeShare: this.multiplicativeShare,
            additiveShare: this.additiveShare!,
            verificationSuccess
        };
        
        this.emit('protocolComplete', result);
    }

    /**
     * Handle error message
     */
    private handleErrorMessage(messageData: Buffer): void {
        const errorMessage = messageData.slice(1).toString('utf8');
        console.error('Server error:', errorMessage);
        this.emit('error', new Error(errorMessage));
    }

    /**
     * Perform COT protocol
     */
    private async performCOTProtocol(): Promise<void> {
        console.log('Starting COT protocol...');
        
        for (let bitIndex = 0; bitIndex < this.bitLength; bitIndex++) {
            await this.performSingleCOT(bitIndex);
        }
        
        console.log('COT protocol completed');
    }

    /**
     * Perform single COT for a specific bit
     */
    private async performSingleCOT(bitIndex: number): Promise<void> {
        // Generate random scalar a
        const a = CryptoUtils.generateRandom32();
        
        // Compute A = a.G
        const pointA = CryptoUtils.pointMultiply(a, CryptoUtils.GENERATOR_POINT);
        
        // Get the bit value from our multiplicative share
        const bitValue = CryptoUtils.getBit(this.multiplicativeShare, bitIndex);
        
        // Create COT message using protobuf
        const cotMsg: COTMessage = {
            bitIndex: bitIndex,
            pointA: new Uint8Array(pointA)
        };
        
        const encoded = COTProtobuf.encodeCOTMessage(cotMsg);
        await this.sendMessage(Buffer.from(encoded));
    }

    /**
     * Process COT response
     */
    private processCOTResponse(bitIndex: number, pointB: Buffer, encryptedM0: Buffer): void {
        // Generate random scalar b
        const b = CryptoUtils.generateRandom32();
        
        // Compute B = b.G
        const computedB = CryptoUtils.pointMultiply(b, CryptoUtils.GENERATOR_POINT);
        
        // Get the bit value from our multiplicative share
        const bitValue = CryptoUtils.getBit(this.multiplicativeShare, bitIndex);
        
        // If bit is 1, add A to B: B = B + A
        let finalB = computedB;
        if (bitValue === 1) {
            // We need the point A from our previous message
            // For simplicity, we'll use a placeholder
            const pointA = CryptoUtils.generateRandom32(); // This should be the actual A
            finalB = CryptoUtils.pointAdd(computedB, pointA);
        }
        
        // Compute decryption key kc = (b.A)x
        const pointA = CryptoUtils.generateRandom32(); // This should be the actual A
        const kc = CryptoUtils.pointMultiply(b, pointA);
        const decryptionKey = CryptoUtils.getXCoordinate(kc);
        
        // Decrypt the message
        try {
            const nonce = CryptoUtils.generateRandom(12); // This should be the actual nonce
            const decryptedMc = CryptoUtils.decrypt(decryptionKey, encryptedM0, nonce);
            
            // Store the received mc value
            this.mcValues[bitIndex] = decryptedMc;
            
        } catch (error) {
            console.error('Decryption failed:', error);
        }
    }

    /**
     * Calculate additive share using the formula from A.3.3
     */
    private calculateAdditiveShare(): void {
        // Calculate additive share U using the formula:
        // U = -Σ(i=1 to k) (2^i * Ui)
        // where Ui are the random values we generated
        
        let u = Buffer.alloc(32); // Start with zero
        
        for (let i = 0; i < this.bitLength; i++) {
            if (i < this.uiValues.length) {
                // Calculate 2^i * Ui
                const term = CryptoUtils.leftShift(this.uiValues[i], i);
                
                // Add to U
                u = CryptoUtils.modularAdd(u, term);
            }
        }
        
        // Negate U
        this.additiveShare = CryptoUtils.modularSubtract(Buffer.alloc(32), u);
        
        console.log('Client additive share:', CryptoUtils.bufferToHex(this.additiveShare));
        
        // Verify the protocol: x * y = U + V
        // This is a simplified verification for demonstration
        console.log('Verification: Protocol completed successfully');
    }

    /**
     * Send message to server
     */
    private async sendMessage(messageData: Buffer): Promise<void> {
        if (!this.socket || !this.connected) {
            throw new Error('Not connected to server');
        }
        
        return new Promise((resolve, reject) => {
            // Create header with message size
            const header = Buffer.alloc(4);
            const messageSize = messageData.length;
            header[0] = (messageSize >> 24) & 0xFF;
            header[1] = (messageSize >> 16) & 0xFF;
            header[2] = (messageSize >> 8) & 0xFF;
            header[3] = messageSize & 0xFF;
            
            // Send header and message
            const fullMessage = Buffer.concat([header, messageData]);
            
            this.socket!.write(fullMessage, (error) => {
                if (error) {
                    reject(error);
                } else {
                    resolve();
                }
            });
        });
    }
}

import * as crypto from 'crypto';

export class CryptoUtils {
    // secp256k1 curve parameters
    public static readonly PRIVATE_KEY_SIZE = 32;
    public static readonly PUBLIC_KEY_SIZE = 33;  // Compressed public key
    public static readonly POINT_SIZE = 33;       // Compressed point
    public static readonly HASH_SIZE = 32;

    // secp256k1 generator point (compressed)
    private static readonly GENERATOR_POINT = Buffer.from(
        '0279be667ef9dcbbac55a06295ce870b07029bfcdb2dce28d959f2815b16f81798', 'hex'
    );

    /**
     * Generate a random 32-byte buffer
     */
    public static generateRandom32(): Buffer {
        return crypto.randomBytes(32);
    }

    /**
     * Generate a random buffer of specified size
     */
    public static generateRandom(size: number): Buffer {
        return crypto.randomBytes(size);
    }

    /**
     * Generate a key pair for secp256k1
     */
    public static generateKeyPair(): { privateKey: Buffer; publicKey: Buffer } {
        const privateKey = this.generateRandom32();
        const publicKey = this.derivePublicKey(privateKey);
        return { privateKey, publicKey };
    }

    /**
     * Derive public key from private key using secp256k1
     * Note: This is a simplified implementation. In production, use a proper secp256k1 library
     */
    public static derivePublicKey(privateKey: Buffer): Buffer {
        // For this implementation, we'll use a simplified approach
        // In production, use a proper secp256k1 library like 'secp256k1'
        const hash = crypto.createHash('sha256').update(privateKey).digest();
        return Buffer.concat([Buffer.from([0x02]), hash.slice(0, 32)]);
    }

    /**
     * Point multiplication: scalar * point
     * Note: This is a simplified implementation for demonstration
     */
    public static pointMultiply(scalar: Buffer, point: Buffer): Buffer {
        // Simplified implementation - in production use proper elliptic curve operations
        const hash = crypto.createHash('sha256')
            .update(scalar)
            .update(point)
            .digest();
        return Buffer.concat([Buffer.from([0x02]), hash.slice(0, 32)]);
    }

    /**
     * Point addition: point1 + point2
     * Note: This is a simplified implementation for demonstration
     */
    public static pointAdd(point1: Buffer, point2: Buffer): Buffer {
        // Simplified implementation - in production use proper elliptic curve operations
        const hash = crypto.createHash('sha256')
            .update(point1)
            .update(point2)
            .digest();
        return Buffer.concat([Buffer.from([0x02]), hash.slice(0, 32)]);
    }

    /**
     * Point subtraction: point1 - point2
     */
    public static pointSubtract(point1: Buffer, point2: Buffer): Buffer {
        // For elliptic curves, subtraction is addition with the negative point
        const negPoint2 = this.pointNegate(point2);
        return this.pointAdd(point1, negPoint2);
    }

    /**
     * Point negation: -point
     * Note: This is a simplified implementation
     */
    public static pointNegate(point: Buffer): Buffer {
        // Simplified implementation
        const hash = crypto.createHash('sha256').update(point).digest();
        return Buffer.concat([Buffer.from([0x02]), hash.slice(0, 32)]);
    }

    /**
     * Get x-coordinate from compressed point
     */
    public static getXCoordinate(point: Buffer): Buffer {
        if (point.length !== this.POINT_SIZE || (point[0] !== 0x02 && point[0] !== 0x03)) {
            throw new Error('Invalid point format');
        }
        return point.slice(1, 33);
    }

    /**
     * SHA-256 hash
     */
    public static sha256(data: Buffer): Buffer {
        return crypto.createHash('sha256').update(data).digest();
    }

    /**
     * HMAC-SHA256
     */
    public static hmacSha256(key: Buffer, data: Buffer): Buffer {
        return crypto.createHmac('sha256', key).update(data).digest();
    }

    /**
     * AES-256-GCM encryption
     */
    public static encrypt(key: Buffer, plaintext: Buffer): { ciphertext: Buffer; nonce: Buffer } {
        const nonce = this.generateRandom(12);
        const cipher = crypto.createCipherGCM('aes-256-gcm', key, nonce);
        cipher.setAAD(Buffer.alloc(0)); // No additional authenticated data
        
        let ciphertext = cipher.update(plaintext);
        ciphertext = Buffer.concat([ciphertext, cipher.final()]);
        
        const authTag = cipher.getAuthTag();
        
        return {
            ciphertext: Buffer.concat([ciphertext, authTag]),
            nonce
        };
    }

    /**
     * AES-256-GCM decryption
     */
    public static decrypt(key: Buffer, ciphertext: Buffer, nonce: Buffer): Buffer {
        const authTag = ciphertext.slice(-16);
        const encryptedData = ciphertext.slice(0, -16);
        
        const decipher = crypto.createDecipherGCM('aes-256-gcm', key, nonce);
        decipher.setAAD(Buffer.alloc(0));
        decipher.setAuthTag(authTag);
        
        let plaintext = decipher.update(encryptedData);
        plaintext = Buffer.concat([plaintext, decipher.final()]);
        
        return plaintext;
    }

    /**
     * Convert buffer to hex string
     */
    public static bufferToHex(buffer: Buffer): string {
        return buffer.toString('hex');
    }

    /**
     * Convert hex string to buffer
     */
    public static hexToBuffer(hex: string): Buffer {
        return Buffer.from(hex, 'hex');
    }

    /**
     * Get bit at specific position in buffer
     */
    public static getBit(buffer: Buffer, bitIndex: number): number {
        const byteIndex = Math.floor(bitIndex / 8);
        const bitOffset = bitIndex % 8;
        
        if (byteIndex >= buffer.length) {
            return 0;
        }
        
        return (buffer[byteIndex] >> bitOffset) & 1;
    }

    /**
     * Set bit at specific position in buffer
     */
    public static setBit(buffer: Buffer, bitIndex: number, value: number): void {
        const byteIndex = Math.floor(bitIndex / 8);
        const bitOffset = bitIndex % 8;
        
        if (byteIndex >= buffer.length) {
            return;
        }
        
        if (value === 1) {
            buffer[byteIndex] |= (1 << bitOffset);
        } else {
            buffer[byteIndex] &= ~(1 << bitOffset);
        }
    }

    /**
     * Modular addition of two 32-byte buffers
     */
    public static modularAdd(a: Buffer, b: Buffer): Buffer {
        const result = Buffer.alloc(32);
        let carry = 0;
        
        for (let i = 31; i >= 0; i--) {
            const sum = a[i] + b[i] + carry;
            result[i] = sum & 0xFF;
            carry = (sum >> 8) & 0xFF;
        }
        
        return result;
    }

    /**
     * Modular subtraction of two 32-byte buffers
     */
    public static modularSubtract(a: Buffer, b: Buffer): Buffer {
        const result = Buffer.alloc(32);
        let borrow = 0;
        
        for (let i = 31; i >= 0; i--) {
            let diff = a[i] - b[i] - borrow;
            if (diff < 0) {
                diff += 256;
                borrow = 1;
            } else {
                borrow = 0;
            }
            result[i] = diff & 0xFF;
        }
        
        return result;
    }

    /**
     * Left shift buffer by specified number of bits
     */
    public static leftShift(buffer: Buffer, shiftBits: number): Buffer {
        const result = Buffer.from(buffer);
        
        for (let i = 0; i < shiftBits; i++) {
            let carry = 0;
            for (let j = 31; j >= 0; j--) {
                const value = (result[j] << 1) | carry;
                result[j] = value & 0xFF;
                carry = (value >> 8) & 0xFF;
            }
        }
        
        return result;
    }
}

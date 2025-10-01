// Protocol Buffer definitions for COT messages
export interface InitMessage {
    publicKey?: Uint8Array;
    bitLength?: number;
}

export interface BaseOTMessage {
    pointA?: Uint8Array;
    pointB?: Uint8Array;
    encryptedM0?: Uint8Array;
    encryptedM1?: Uint8Array;
}

export interface COTMessage {
    bitIndex?: number;
    pointA?: Uint8Array;
    pointB?: Uint8Array;
    encryptedM0?: Uint8Array;
    encryptedM1?: Uint8Array;
}

export interface ResultMessage {
    multiplicativeShare?: Uint8Array;
    additiveShare?: Uint8Array;
    verificationSuccess?: boolean;
}

export interface ErrorMessage {
    errorMessage?: string;
    errorCode?: number;
}

export interface Message {
    init?: InitMessage;
    baseOt?: BaseOTMessage;
    cot?: COTMessage;
    result?: ResultMessage;
    error?: ErrorMessage;
}

// Simple protobuf encoding/decoding functions
export class COTProtobuf {
    static encodeInitMessage(msg: InitMessage): Uint8Array {
        const buffer = new ArrayBuffer(64);
        const view = new DataView(buffer);
        let offset = 0;
        
        if (msg.publicKey) {
            view.setUint8(offset++, 0x0A); // field 1, wire type 2
            view.setUint8(offset++, msg.publicKey.length);
            for (let i = 0; i < msg.publicKey.length; i++) {
                view.setUint8(offset++, msg.publicKey[i]);
            }
        }
        
        if (msg.bitLength !== undefined) {
            view.setUint8(offset++, 0x10); // field 2, wire type 0
            view.setUint32(offset, msg.bitLength, true);
            offset += 4;
        }
        
        return new Uint8Array(buffer, 0, offset);
    }
    
    static decodeInitMessage(data: Uint8Array): InitMessage {
        const msg: InitMessage = {};
        let offset = 0;
        
        while (offset < data.length) {
            const tag = data[offset++];
            const field = tag >> 3;
            const wireType = tag & 7;
            
            if (field === 1 && wireType === 2) { // publicKey
                const length = data[offset++];
                msg.publicKey = data.slice(offset, offset + length);
                offset += length;
            } else if (field === 2 && wireType === 0) { // bitLength
                msg.bitLength = data[offset] | (data[offset + 1] << 8) | 
                               (data[offset + 2] << 16) | (data[offset + 3] << 24);
                offset += 4;
            } else {
                // Skip unknown field
                offset++;
            }
        }
        
        return msg;
    }
    
    static encodeCOTMessage(msg: COTMessage): Uint8Array {
        const buffer = new ArrayBuffer(128);
        const view = new DataView(buffer);
        let offset = 0;
        
        if (msg.bitIndex !== undefined) {
            view.setUint8(offset++, 0x08); // field 1, wire type 0
            view.setUint32(offset, msg.bitIndex, true);
            offset += 4;
        }
        
        if (msg.pointA) {
            view.setUint8(offset++, 0x12); // field 2, wire type 2
            view.setUint8(offset++, msg.pointA.length);
            for (let i = 0; i < msg.pointA.length; i++) {
                view.setUint8(offset++, msg.pointA[i]);
            }
        }
        
        return new Uint8Array(buffer, 0, offset);
    }
    
    static decodeCOTMessage(data: Uint8Array): COTMessage {
        const msg: COTMessage = {};
        let offset = 0;
        
        while (offset < data.length) {
            const tag = data[offset++];
            const field = tag >> 3;
            const wireType = tag & 7;
            
            if (field === 1 && wireType === 0) { // bitIndex
                msg.bitIndex = data[offset] | (data[offset + 1] << 8) | 
                              (data[offset + 2] << 16) | (data[offset + 3] << 24);
                offset += 4;
            } else if (field === 2 && wireType === 2) { // pointA
                const length = data[offset++];
                msg.pointA = data.slice(offset, offset + length);
                offset += length;
            } else if (field === 3 && wireType === 2) { // pointB
                const length = data[offset++];
                msg.pointB = data.slice(offset, offset + length);
                offset += length;
            } else if (field === 4 && wireType === 2) { // encryptedM0
                const length = data[offset++];
                msg.encryptedM0 = data.slice(offset, offset + length);
                offset += length;
            } else if (field === 5 && wireType === 2) { // encryptedM1
                const length = data[offset++];
                msg.encryptedM1 = data.slice(offset, offset + length);
                offset += length;
            } else {
                // Skip unknown field
                offset++;
            }
        }
        
        return msg;
    }
    
    static encodeResultMessage(msg: ResultMessage): Uint8Array {
        const buffer = new ArrayBuffer(128);
        const view = new DataView(buffer);
        let offset = 0;
        
        if (msg.multiplicativeShare) {
            view.setUint8(offset++, 0x0A); // field 1, wire type 2
            view.setUint8(offset++, msg.multiplicativeShare.length);
            for (let i = 0; i < msg.multiplicativeShare.length; i++) {
                view.setUint8(offset++, msg.multiplicativeShare[i]);
            }
        }
        
        if (msg.additiveShare) {
            view.setUint8(offset++, 0x12); // field 2, wire type 2
            view.setUint8(offset++, msg.additiveShare.length);
            for (let i = 0; i < msg.additiveShare.length; i++) {
                view.setUint8(offset++, msg.additiveShare[i]);
            }
        }
        
        if (msg.verificationSuccess !== undefined) {
            view.setUint8(offset++, 0x18); // field 3, wire type 0
            view.setUint8(offset++, msg.verificationSuccess ? 1 : 0);
        }
        
        return new Uint8Array(buffer, 0, offset);
    }
    
    static decodeResultMessage(data: Uint8Array): ResultMessage {
        const msg: ResultMessage = {};
        let offset = 0;
        
        while (offset < data.length) {
            const tag = data[offset++];
            const field = tag >> 3;
            const wireType = tag & 7;
            
            if (field === 1 && wireType === 2) { // multiplicativeShare
                const length = data[offset++];
                msg.multiplicativeShare = data.slice(offset, offset + length);
                offset += length;
            } else if (field === 2 && wireType === 2) { // additiveShare
                const length = data[offset++];
                msg.additiveShare = data.slice(offset, offset + length);
                offset += length;
            } else if (field === 3 && wireType === 0) { // verificationSuccess
                msg.verificationSuccess = data[offset] !== 0;
                offset++;
            } else {
                // Skip unknown field
                offset++;
            }
        }
        
        return msg;
    }
}

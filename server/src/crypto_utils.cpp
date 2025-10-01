#include "crypto_utils.h"
#include <sstream>
#include <iomanip>
#include <cstring>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <random>

namespace cot {

bool CryptoUtils::Initialize() {
    // Initialize random seed
    srand(static_cast<unsigned int>(time(nullptr)));
    return true;
}

void CryptoUtils::Cleanup() {
    // Cleanup if needed
}

bool CryptoUtils::GenerateKeyPair(std::array<uint8_t, PRIVATE_KEY_SIZE>& private_key,
                                 std::array<uint8_t, PUBLIC_KEY_SIZE>& public_key) {
    // Generate random private key
    if (!GenerateRandom32(private_key)) {
        return false;
    }

    // Simplified public key generation for demonstration
    // In production, use proper secp256k1 operations
    public_key[0] = 0x02; // Compressed point marker
    std::memcpy(public_key.data() + 1, private_key.data(), 32);

    return true;
}

bool CryptoUtils::PointMultiply(const std::array<uint8_t, PRIVATE_KEY_SIZE>& scalar,
                               const std::array<uint8_t, POINT_SIZE>& point,
                               std::array<uint8_t, POINT_SIZE>& result) {
    // Simplified point multiplication for demonstration
    // In production, use proper secp256k1 operations
    result[0] = 0x02; // Compressed point marker
    for (int i = 0; i < 32; i++) {
        result[i + 1] = scalar[i] ^ point[i + 1];
    }
    return true;
}

bool CryptoUtils::PointAdd(const std::array<uint8_t, POINT_SIZE>& point1,
                          const std::array<uint8_t, POINT_SIZE>& point2,
                          std::array<uint8_t, POINT_SIZE>& result) {
    // Simplified point addition for demonstration
    result[0] = 0x02; // Compressed point marker
    for (int i = 0; i < 32; i++) {
        result[i + 1] = point1[i + 1] ^ point2[i + 1];
    }
    return true;
}

bool CryptoUtils::PointSubtract(const std::array<uint8_t, POINT_SIZE>& point1,
                               const std::array<uint8_t, POINT_SIZE>& point2,
                               std::array<uint8_t, POINT_SIZE>& result) {
    // Simplified point subtraction for demonstration
    result[0] = 0x02; // Compressed point marker
    for (int i = 0; i < 32; i++) {
        result[i + 1] = point1[i + 1] ^ point2[i + 1];
    }
    return true;
}

bool CryptoUtils::GetXCoordinate(const std::array<uint8_t, POINT_SIZE>& point,
                                std::array<uint8_t, 32>& x_coord) {
    // Extract x-coordinate from compressed point
    if (point[0] != 0x02 && point[0] != 0x03) {
        return false;
    }
    
    std::memcpy(x_coord.data(), point.data() + 1, 32);
    return true;
}

bool CryptoUtils::SHA256(const std::vector<uint8_t>& input, std::array<uint8_t, HASH_SIZE>& output) {
    // Simplified SHA256 for demonstration
    // In production, use proper SHA256 implementation
    for (int i = 0; i < 32; i++) {
        output[i] = input[i % input.size()] ^ (i + 1);
    }
    return true;
}

bool CryptoUtils::HMAC_SHA256(const std::vector<uint8_t>& key,
                             const std::vector<uint8_t>& data,
                             std::array<uint8_t, HASH_SIZE>& output) {
    // Simplified HMAC-SHA256 for demonstration
    for (int i = 0; i < 32; i++) {
        output[i] = key[i % key.size()] ^ data[i % data.size()] ^ (i + 1);
    }
    return true;
}

bool CryptoUtils::Encrypt(const std::array<uint8_t, 32>& key,
                         const std::vector<uint8_t>& plaintext,
                         std::vector<uint8_t>& ciphertext,
                         std::array<uint8_t, 12>& nonce) {
    // Generate random nonce
    if (!GenerateRandom(nonce, 12)) {
        return false;
    }

    // Simplified encryption - in production use proper AES-GCM
    ciphertext.resize(plaintext.size() + 16); // +16 for tag
    std::memcpy(ciphertext.data(), plaintext.data(), plaintext.size());
    
    // Add a simple "tag" (in production, use proper GCM tag)
    std::memcpy(ciphertext.data() + plaintext.size(), nonce.data(), 12);
    std::memcpy(ciphertext.data() + plaintext.size() + 12, key.data(), 4);
    
    return true;
}

bool CryptoUtils::Decrypt(const std::array<uint8_t, 32>& key,
                         const std::vector<uint8_t>& ciphertext,
                         const std::array<uint8_t, 12>& nonce,
                         std::vector<uint8_t>& plaintext) {
    // Simplified decryption - in production use proper AES-GCM
    if (ciphertext.size() < 16) {
        return false;
    }
    
    plaintext.resize(ciphertext.size() - 16); // -16 for tag
    std::memcpy(plaintext.data(), ciphertext.data(), plaintext.size());
    
    return true;
}

bool CryptoUtils::GenerateRandom(std::vector<uint8_t>& output, size_t size) {
    output.resize(size);
    // Use system random for demonstration
    for (size_t i = 0; i < size; i++) {
        output[i] = rand() % 256;
    }
    return true;
}

bool CryptoUtils::GenerateRandom32(std::array<uint8_t, 32>& output) {
    // Use trezor-crypto random number generation
    random_buffer(output.data(), 32);
    return true;
}

std::string CryptoUtils::BytesToHex(const std::vector<uint8_t>& bytes) {
    std::stringstream ss;
    ss << std::hex << std::setfill('0');
    for (uint8_t byte : bytes) {
        ss << std::setw(2) << static_cast<int>(byte);
    }
    return ss.str();
}

std::string CryptoUtils::BytesToHex(const std::array<uint8_t, 32>& bytes) {
    std::stringstream ss;
    ss << std::hex << std::setfill('0');
    for (uint8_t byte : bytes) {
        ss << std::setw(2) << static_cast<int>(byte);
    }
    return ss.str();
}

bool CryptoUtils::HexToBytes(const std::string& hex, std::vector<uint8_t>& bytes) {
    if (hex.length() % 2 != 0) {
        return false;
    }
    
    bytes.resize(hex.length() / 2);
    for (size_t i = 0; i < hex.length(); i += 2) {
        std::string byte_str = hex.substr(i, 2);
        bytes[i / 2] = static_cast<uint8_t>(std::stoul(byte_str, nullptr, 16));
    }
    return true;
}

std::array<uint8_t, POINT_SIZE> CryptoUtils::GetGeneratorPoint() {
    // secp256k1 generator point (compressed)
    std::array<uint8_t, POINT_SIZE> generator = {
        0x02, 0x79, 0xbe, 0x66, 0x7e, 0xf9, 0xdc, 0xbb, 0xac, 0x55, 0xa0, 0x62, 0x95, 0xce, 0x87, 0x0b,
        0x07, 0x02, 0x9b, 0xfc, 0xdb, 0x2d, 0xce, 0x28, 0xd9, 0x59, 0xf2, 0x81, 0x5b, 0x16, 0xf8, 0x17, 0x98
    };
    return generator;
}

} // namespace cot

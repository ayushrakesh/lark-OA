#pragma once

#include <vector>
#include <array>
#include <cstdint>
#include <string>

namespace cot {

// secp256k1 curve parameters
constexpr size_t PRIVATE_KEY_SIZE = 32;
constexpr size_t PUBLIC_KEY_SIZE = 33;  // Compressed public key
constexpr size_t POINT_SIZE = 33;       // Compressed point
constexpr size_t HASH_SIZE = 32;

class CryptoUtils {
public:
    // Initialize crypto context
    static bool Initialize();
    static void Cleanup();

    // Key generation
    static bool GenerateKeyPair(std::array<uint8_t, PRIVATE_KEY_SIZE>& private_key,
                               std::array<uint8_t, PUBLIC_KEY_SIZE>& public_key);

    // Point operations
    static bool PointMultiply(const std::array<uint8_t, PRIVATE_KEY_SIZE>& scalar,
                             const std::array<uint8_t, POINT_SIZE>& point,
                             std::array<uint8_t, POINT_SIZE>& result);
    
    static bool PointAdd(const std::array<uint8_t, POINT_SIZE>& point1,
                        const std::array<uint8_t, POINT_SIZE>& point2,
                        std::array<uint8_t, POINT_SIZE>& result);

    static bool PointSubtract(const std::array<uint8_t, POINT_SIZE>& point1,
                             const std::array<uint8_t, POINT_SIZE>& point2,
                             std::array<uint8_t, POINT_SIZE>& result);

    // Get x-coordinate from point
    static bool GetXCoordinate(const std::array<uint8_t, POINT_SIZE>& point,
                              std::array<uint8_t, 32>& x_coord);

    // Hash functions
    static bool SHA256(const std::vector<uint8_t>& input, std::array<uint8_t, HASH_SIZE>& output);
    static bool HMAC_SHA256(const std::vector<uint8_t>& key,
                           const std::vector<uint8_t>& data,
                           std::array<uint8_t, HASH_SIZE>& output);

    // Encryption/Decryption using AES-256-GCM
    static bool Encrypt(const std::array<uint8_t, 32>& key,
                       const std::vector<uint8_t>& plaintext,
                       std::vector<uint8_t>& ciphertext,
                       std::array<uint8_t, 12>& nonce);

    static bool Decrypt(const std::array<uint8_t, 32>& key,
                       const std::vector<uint8_t>& ciphertext,
                       const std::array<uint8_t, 12>& nonce,
                       std::vector<uint8_t>& plaintext);

    // Random number generation
    static bool GenerateRandom(std::vector<uint8_t>& output, size_t size);
    static bool GenerateRandom32(std::array<uint8_t, 32>& output);

    // Utility functions
    static std::string BytesToHex(const std::vector<uint8_t>& bytes);
    static std::string BytesToHex(const std::array<uint8_t, 32>& bytes);
    static bool HexToBytes(const std::string& hex, std::vector<uint8_t>& bytes);
    
    // secp256k1 generator point
    static std::array<uint8_t, POINT_SIZE> GetGeneratorPoint();
};

} // namespace cot

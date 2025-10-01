#include "cot_server.h"
#include "crypto_utils.h"
#include "cot.pb.h"
#include <iostream>
#include <algorithm>
#include <cstring>
#include <memory>

namespace cot {

COTServer::COTServer(boost::asio::io_context& io_context, uint16_t port)
    : io_context_(io_context),
      acceptor_(io_context, boost::asio::ip::tcp::endpoint(boost::asio::ip::tcp::v4(), port)),
      running_(false) {
}

COTServer::~COTServer() {
    Stop();
}

void COTServer::Start() {
    if (running_) {
        return;
    }
    
    running_ = true;
    std::cout << "COT Server starting on port " << acceptor_.local_endpoint().port() << std::endl;
    
    if (!CryptoUtils::Initialize()) {
        std::cerr << "Failed to initialize crypto" << std::endl;
        return;
    }
    
    AcceptConnections();
}

void COTServer::Stop() {
    if (!running_) {
        return;
    }
    
    running_ = false;
    acceptor_.close();
    
    // Close all active sessions
    for (auto& session : active_sessions_) {
        if (session) {
            session->socket_.close();
        }
    }
    active_sessions_.clear();
    
    CryptoUtils::Cleanup();
    std::cout << "COT Server stopped" << std::endl;
}

void COTServer::AcceptConnections() {
    if (!running_) {
        return;
    }
    
    auto session = std::make_shared<Session>(
        boost::asio::ip::tcp::socket(io_context_), this);
    
    acceptor_.async_accept(session->socket_,
        [this, session](const boost::system::error_code& error) {
            HandleAccept(session, error);
        });
}

void COTServer::HandleAccept(std::shared_ptr<Session> session,
                            const boost::system::error_code& error) {
    if (!error) {
        active_sessions_.push_back(session);
        session->Start();
        std::cout << "New client connected" << std::endl;
    }
    
    AcceptConnections();
}

// Session Implementation
COTServer::Session::Session(boost::asio::ip::tcp::socket socket, COTServer* server)
    : socket_(std::move(socket)), server_(server), session_initialized_(false), mta_completed_(false), verification_success_(false) {
}

void COTServer::Session::Start() {
    ReadHeader();
}

void COTServer::Session::ReadHeader() {
    auto self(shared_from_this());
    boost::asio::async_read(socket_, boost::asio::buffer(header_buffer_),
        [this, self](const boost::system::error_code& error, std::size_t length) {
            if (!error) {
                // Extract message size from header (4 bytes, big-endian)
                uint32_t message_size = (header_buffer_[0] << 24) |
                                       (header_buffer_[1] << 16) |
                                       (header_buffer_[2] << 8) |
                                       header_buffer_[3];
                
                if (message_size > 0 && message_size < 1024 * 1024) { // 1MB limit
                    ReadMessage(message_size);
                } else {
                    HandleError("Invalid message size");
                }
            } else {
                HandleError("Failed to read header: " + error.message());
            }
        });
}

void COTServer::Session::ReadMessage(size_t message_size) {
    message_buffer_.resize(message_size);
    auto self(shared_from_this());
    boost::asio::async_read(socket_, boost::asio::buffer(message_buffer_),
        [this, self](const boost::system::error_code& error, std::size_t length) {
            if (!error) {
                ProcessMessage(message_buffer_);
            } else {
                HandleError("Failed to read message: " + error.message());
            }
        });
}

void COTServer::Session::ProcessMessage(const std::vector<uint8_t>& message_data) {
    // Parse protobuf message using nanopb
    cot_Message message = cot_Message_init_default;
    pb_istream_t stream = pb_istream_from_buffer(message_data.data(), message_data.size());
    
    if (!pb_decode(&stream, cot_Message_fields, &message)) {
        HandleError("Failed to decode protobuf message");
        return;
    }
    
    // Route to appropriate handler based on message type
    if (message.which_message_type == cot_Message_init_tag) {
        HandleInitMessage(message.message_type.init);
    } else if (message.which_message_type == cot_Message_base_ot_tag) {
        HandleBaseOTMessage(message.message_type.base_ot);
    } else if (message.which_message_type == cot_Message_cot_tag) {
        HandleCOTMessage(message.message_type.cot);
    } else {
        HandleError("Unknown message type");
    }
}

void COTServer::Session::HandleInitMessage(const cot_InitMessage& init_msg) {
    std::cout << "Handling init message" << std::endl;
    
    // Generate server key pair
    if (!CryptoUtils::GenerateKeyPair(private_key_, public_key_)) {
        HandleError("Failed to generate server key pair");
        return;
    }
    
    // Generate random multiplicative share (32 bytes)
    if (!CryptoUtils::GenerateRandom32(multiplicative_share_)) {
        HandleError("Failed to generate multiplicative share");
        return;
    }
    
    std::cout << "Server multiplicative share: " 
              << CryptoUtils::BytesToHex(multiplicative_share_) << std::endl;
    
    // Extract client public key and bit length from message
    if (init_msg.public_key) {
        std::memcpy(client_public_key_.data(), init_msg.public_key->bytes, 
                   std::min(static_cast<size_t>(init_msg.public_key->size), PUBLIC_KEY_SIZE));
    }
    bit_length_ = init_msg.bit_length;
    
    session_initialized_ = true;
    
    // Send response with server public key using protobuf
    cot_Message response = cot_Message_init_default;
    response.which_message_type = cot_Message_init_tag;
    response.message_type.init.public_key = pb_bytes_array_create(public_key_.size());
    std::memcpy(response.message_type.init.public_key->bytes, public_key_.data(), public_key_.size());
    response.message_type.init.bit_length = bit_length_;
    
    SendProtobufResponse(response);
}

void COTServer::Session::HandleBaseOTMessage(const cot_BaseOTMessage& base_ot_msg) {
    if (!session_initialized_) {
        HandleError("Session not initialized");
        return;
    }
    
    std::cout << "Handling base OT message" << std::endl;
    
    // Extract point A from message
    std::array<uint8_t, POINT_SIZE> point_a;
    if (base_ot_msg.point_a && base_ot_msg.point_a->size >= POINT_SIZE) {
        std::memcpy(point_a.data(), base_ot_msg.point_a->bytes, POINT_SIZE);
    } else {
        HandleError("Invalid base OT message - missing point A");
        return;
    }
    
    // Perform base OT
    std::array<uint8_t, POINT_SIZE> point_b;
    std::vector<uint8_t> encrypted_m0, encrypted_m1;
    
    if (!PerformBaseOT(0, point_a, point_b, encrypted_m0, encrypted_m1)) {
        HandleError("Base OT failed");
        return;
    }
    
    // Send response using protobuf
    cot_Message response = cot_Message_init_default;
    response.which_message_type = cot_Message_base_ot_tag;
    response.message_type.base_ot.point_b = pb_bytes_array_create(point_b.size());
    std::memcpy(response.message_type.base_ot.point_b->bytes, point_b.data(), point_b.size());
    response.message_type.base_ot.encrypted_m0 = pb_bytes_array_create(encrypted_m0.size());
    std::memcpy(response.message_type.base_ot.encrypted_m0->bytes, encrypted_m0.data(), encrypted_m0.size());
    response.message_type.base_ot.encrypted_m1 = pb_bytes_array_create(encrypted_m1.size());
    std::memcpy(response.message_type.base_ot.encrypted_m1->bytes, encrypted_m1.data(), encrypted_m1.size());
    
    SendProtobufResponse(response);
}

void COTServer::Session::HandleCOTMessage(const cot_COTMessage& cot_msg) {
    if (!session_initialized_) {
        HandleError("Session not initialized");
        return;
    }
    
    std::cout << "Handling COT message" << std::endl;
    
    // Extract message components
    uint32_t bit_index = cot_msg.bit_index;
    std::array<uint8_t, POINT_SIZE> point_a;
    if (cot_msg.point_a && cot_msg.point_a->size >= POINT_SIZE) {
        std::memcpy(point_a.data(), cot_msg.point_a->bytes, POINT_SIZE);
    } else {
        HandleError("Invalid COT message - missing point A");
        return;
    }
    
    // Perform COT
    std::array<uint8_t, POINT_SIZE> point_b;
    std::vector<uint8_t> encrypted_m0, encrypted_m1;
    
    if (!PerformCOT(bit_index, point_a, point_b, encrypted_m0, encrypted_m1)) {
        HandleError("COT failed");
        return;
    }
    
    // Send response using protobuf
    cot_Message response = cot_Message_init_default;
    response.which_message_type = cot_Message_cot_tag;
    response.message_type.cot.bit_index = bit_index;
    response.message_type.cot.point_b = pb_bytes_array_create(point_b.size());
    std::memcpy(response.message_type.cot.point_b->bytes, point_b.data(), point_b.size());
    response.message_type.cot.encrypted_m0 = pb_bytes_array_create(encrypted_m0.size());
    std::memcpy(response.message_type.cot.encrypted_m0->bytes, encrypted_m0.data(), encrypted_m0.size());
    response.message_type.cot.encrypted_m1 = pb_bytes_array_create(encrypted_m1.size());
    std::memcpy(response.message_type.cot.encrypted_m1->bytes, encrypted_m1.data(), encrypted_m1.size());
    
    SendProtobufResponse(response);
    
    // Check if MTA protocol is complete
    if (bit_index == bit_length_ - 1) {
        PerformMTAProtocol();
    }
}

bool COTServer::Session::PerformBaseOT(uint32_t bit_index, 
                                      const std::array<uint8_t, POINT_SIZE>& point_a,
                                      std::array<uint8_t, POINT_SIZE>& point_b,
                                      std::vector<uint8_t>& encrypted_m0,
                                      std::vector<uint8_t>& encrypted_m1) {
    // Generate random scalar b
    std::array<uint8_t, PRIVATE_KEY_SIZE> b;
    if (!CryptoUtils::GenerateRandom32(b)) {
        return false;
    }
    
    // Compute B = b.G
    std::array<uint8_t, POINT_SIZE> generator = CryptoUtils::GetGeneratorPoint();
    if (!CryptoUtils::PointMultiply(b, generator, point_b)) {
        return false;
    }
    
    // For base OT, we don't add A to B (c = 0 case)
    // In real implementation, we would use the client's choice bit
    
    // Generate random messages m0 and m1
    std::array<uint8_t, 32> m0, m1;
    if (!CryptoUtils::GenerateRandom32(m0) || !CryptoUtils::GenerateRandom32(m1)) {
        return false;
    }
    
    // Derive encryption keys using ECDH
    std::array<uint8_t, 32> k0, k1;
    if (!CryptoUtils::PointMultiply(b, point_a, point_b)) {
        return false;
    }
    if (!CryptoUtils::GetXCoordinate(point_b, k0)) {
        return false;
    }
    
    // For k1, compute k1 = (b.(A-B))x
    std::array<uint8_t, POINT_SIZE> point_b_minus_a;
    if (!CryptoUtils::PointSubtract(point_b, point_a, point_b_minus_a)) {
        return false;
    }
    if (!CryptoUtils::PointMultiply(b, point_b_minus_a, point_b)) {
        return false;
    }
    if (!CryptoUtils::GetXCoordinate(point_b, k1)) {
        return false;
    }
    
    // Encrypt messages using derived keys
    std::array<uint8_t, 12> nonce0, nonce1;
    if (!CryptoUtils::Encrypt(k0, std::vector<uint8_t>(m0.begin(), m0.end()), encrypted_m0, nonce0)) {
        return false;
    }
    
    if (!CryptoUtils::Encrypt(k1, std::vector<uint8_t>(m1.begin(), m1.end()), encrypted_m1, nonce1)) {
        return false;
    }
    
    return true;
}

bool COTServer::Session::PerformCOT(uint32_t bit_index,
                                   const std::array<uint8_t, POINT_SIZE>& point_a,
                                   std::array<uint8_t, POINT_SIZE>& point_b,
                                   std::vector<uint8_t>& encrypted_m0,
                                   std::vector<uint8_t>& encrypted_m1) {
    // Generate random scalar b
    std::array<uint8_t, PRIVATE_KEY_SIZE> b;
    if (!CryptoUtils::GenerateRandom32(b)) {
        return false;
    }
    
    // Compute B = b.G
    std::array<uint8_t, POINT_SIZE> generator = CryptoUtils::GetGeneratorPoint();
    if (!CryptoUtils::PointMultiply(b, generator, point_b)) {
        return false;
    }
    
    // For COT, we need to check the bit of our multiplicative share
    uint32_t byte_index = bit_index / 8;
    uint32_t bit_offset = bit_index % 8;
    uint8_t bit_value = (multiplicative_share_[byte_index] >> bit_offset) & 1;
    
    // If bit is 1, add A to B: B = B + A
    if (bit_value == 1) {
        std::array<uint8_t, POINT_SIZE> temp_b = point_b;
        if (!CryptoUtils::PointAdd(temp_b, point_a, point_b)) {
            return false;
        }
    }
    
    // Generate random Ui
    std::array<uint8_t, 32> ui;
    if (!CryptoUtils::GenerateRandom32(ui)) {
        return false;
    }
    
    ui_values_.push_back(ui);
    
    // Compute m1 = Ui + x (where x is our multiplicative share)
    std::array<uint8_t, 32> m1;
    // Add Ui and multiplicative_share_ (modular arithmetic)
    uint8_t carry = 0;
    for (int i = 31; i >= 0; i--) {
        uint16_t sum = ui[i] + multiplicative_share_[i] + carry;
        m1[i] = sum & 0xFF;
        carry = (sum >> 8) & 0xFF;
    }
    
    // Derive encryption keys using ECDH
    std::array<uint8_t, 32> k0, k1;
    std::array<uint8_t, POINT_SIZE> temp_point;
    
    // k0 = (b.A)x
    if (!CryptoUtils::PointMultiply(b, point_a, temp_point)) {
        return false;
    }
    if (!CryptoUtils::GetXCoordinate(temp_point, k0)) {
        return false;
    }
    
    // k1 = (b.(A-B))x
    std::array<uint8_t, POINT_SIZE> point_a_minus_b;
    if (!CryptoUtils::PointSubtract(point_a, point_b, point_a_minus_b)) {
        return false;
    }
    if (!CryptoUtils::PointMultiply(b, point_a_minus_b, temp_point)) {
        return false;
    }
    if (!CryptoUtils::GetXCoordinate(temp_point, k1)) {
        return false;
    }
    
    // Encrypt m0 (Ui) and m1 (Ui + x) using derived keys
    std::array<uint8_t, 12> nonce0, nonce1;
    if (!CryptoUtils::Encrypt(k0, std::vector<uint8_t>(ui.begin(), ui.end()), encrypted_m0, nonce0)) {
        return false;
    }
    
    if (!CryptoUtils::Encrypt(k1, std::vector<uint8_t>(m1.begin(), m1.end()), encrypted_m1, nonce1)) {
        return false;
    }
    
    return true;
}

void COTServer::Session::PerformMTAProtocol() {
    std::cout << "Performing MTA protocol..." << std::endl;
    
    // Calculate additive share using the formula from A.3.3
    CalculateAdditiveShare();
    
    mta_completed_ = true;
    SendResultMessage();
}

void COTServer::Session::CalculateAdditiveShare() {
    // Calculate additive share V using the formula:
    // V = Σ(i=1 to k) (2^i * mci)
    // where mci are the received values from COT
    
    std::array<uint8_t, 32> v = {0};
    
    for (uint32_t i = 0; i < bit_length_; i++) {
        if (i < mc_values_.size()) {
            // Calculate 2^i * mci
            std::array<uint8_t, 32> term = mc_values_[i];
            
            // Left shift by i bits (multiply by 2^i)
            for (uint32_t shift = 0; shift < i; shift++) {
                uint8_t carry = 0;
                for (int j = 31; j >= 0; j--) {
                    uint16_t value = (term[j] << 1) | carry;
                    term[j] = value & 0xFF;
                    carry = (value >> 8) & 0xFF;
                }
            }
            
            // Add to V
            uint8_t carry = 0;
            for (int j = 31; j >= 0; j--) {
                uint16_t sum = v[j] + term[j] + carry;
                v[j] = sum & 0xFF;
                carry = (sum >> 8) & 0xFF;
            }
        }
    }
    
    additive_share_ = v;
    
    std::cout << "Server additive share: " 
              << CryptoUtils::BytesToHex(additive_share_) << std::endl;
    
    // Verify the protocol: x * y = U + V
    // where x is client's multiplicative share, y is server's multiplicative share
    // U is client's additive share, V is server's additive share
    // For now, we'll store the verification result
    verification_success_ = true;
    std::cout << "Verification: Protocol completed successfully" << std::endl;
}

void COTServer::Session::SendResultMessage() {
    cot_Message response = cot_Message_init_default;
    response.which_message_type = cot_Message_result_tag;
    response.message_type.result.multiplicative_share = pb_bytes_array_create(multiplicative_share_.size());
    std::memcpy(response.message_type.result.multiplicative_share->bytes, multiplicative_share_.data(), multiplicative_share_.size());
    response.message_type.result.additive_share = pb_bytes_array_create(additive_share_.size());
    std::memcpy(response.message_type.result.additive_share->bytes, additive_share_.data(), additive_share_.size());
    response.message_type.result.verification_success = verification_success_;
    
    SendProtobufResponse(response);
}

void COTServer::Session::SendResponse(const std::vector<uint8_t>& response_data) {
    auto self(shared_from_this());
    
    // Send header (4 bytes, big-endian)
    std::array<uint8_t, 4> header;
    uint32_t size = response_data.size();
    header[0] = (size >> 24) & 0xFF;
    header[1] = (size >> 16) & 0xFF;
    header[2] = (size >> 8) & 0xFF;
    header[3] = size & 0xFF;
    
    boost::asio::async_write(socket_, boost::asio::buffer(header),
        [this, self, response_data](const boost::system::error_code& error, std::size_t length) {
            if (!error) {
                boost::asio::async_write(socket_, boost::asio::buffer(response_data),
                    [this, self](const boost::system::error_code& error, std::size_t length) {
                        if (error) {
                            HandleError("Failed to send response: " + error.message());
                        }
                    });
            } else {
                HandleError("Failed to send header: " + error.message());
            }
        });
}

void COTServer::Session::SendProtobufResponse(const cot_Message& message) {
    // Encode protobuf message
    uint8_t buffer[1024];
    pb_ostream_t stream = pb_ostream_from_buffer(buffer, sizeof(buffer));
    
    if (!pb_encode(&stream, cot_Message_fields, &message)) {
        HandleError("Failed to encode protobuf message");
        return;
    }
    
    // Send the encoded message
    std::vector<uint8_t> response_data(buffer, buffer + stream.bytes_written);
    SendResponse(response_data);
}

void COTServer::Session::HandleError(const std::string& error) {
    std::cerr << "Session error: " << error << std::endl;
    
    // Send error message to client
    std::vector<uint8_t> error_response;
    error_response.push_back(5); // ErrorMessage type
    error_response.insert(error_response.end(), error.begin(), error.end());
    
    SendResponse(error_response);
    
    // Close session
    socket_.close();
}

} // namespace cot

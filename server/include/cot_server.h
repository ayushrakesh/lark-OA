#pragma once

#include <boost/asio.hpp>
#include <memory>
#include <array>
#include <vector>
#include <cstdint>
#include "crypto_utils.h"

namespace cot {

// COT Server implementation based on A.3.1, A.3.2, A.3.3
class COTServer {
public:
    COTServer(boost::asio::io_context& io_context, uint16_t port);
    ~COTServer();

    void Start();
    void Stop();

private:
    class Session : public std::enable_shared_from_this<Session> {
    public:
        Session(boost::asio::ip::tcp::socket socket, COTServer* server);
        void Start();

    private:
        void ReadHeader();
        void ReadMessage(size_t message_size);
        void ProcessMessage(const std::vector<uint8_t>& message_data);
        void SendResponse(const std::vector<uint8_t>& response_data);
        void SendProtobufResponse(const cot_Message& message);
        void HandleError(const std::string& error);

        // COT Protocol Implementation
        void HandleInitMessage(const cot_InitMessage& init_msg);
        void HandleBaseOTMessage(const cot_BaseOTMessage& base_ot_msg);
        void HandleCOTMessage(const cot_COTMessage& cot_msg);
        void SendResultMessage();

        // COT Algorithm Methods (A.3.1, A.3.2, A.3.3)
        bool PerformBaseOT(uint32_t bit_index, const std::array<uint8_t, POINT_SIZE>& point_a,
                          std::array<uint8_t, POINT_SIZE>& point_b,
                          std::vector<uint8_t>& encrypted_m0,
                          std::vector<uint8_t>& encrypted_m1);

        bool PerformCOT(uint32_t bit_index, const std::array<uint8_t, POINT_SIZE>& point_a,
                       std::array<uint8_t, POINT_SIZE>& point_b,
                       std::vector<uint8_t>& encrypted_m0,
                       std::vector<uint8_t>& encrypted_m1);

        // MTA Protocol
        void PerformMTAProtocol();
        void CalculateAdditiveShare();

        boost::asio::ip::tcp::socket socket_;
        COTServer* server_;
        std::array<uint8_t, 4> header_buffer_;
        std::vector<uint8_t> message_buffer_;

        // Session state
        std::array<uint8_t, PRIVATE_KEY_SIZE> private_key_;
        std::array<uint8_t, PUBLIC_KEY_SIZE> public_key_;
        std::array<uint8_t, PUBLIC_KEY_SIZE> client_public_key_;
        std::array<uint8_t, 32> multiplicative_share_;
        std::array<uint8_t, 32> additive_share_;
        uint32_t bit_length_;
        bool session_initialized_;
        bool mta_completed_;

        // COT state
        std::vector<std::array<uint8_t, 32>> ui_values_;  // Random Ui values
        std::vector<std::array<uint8_t, 32>> mc_values_;  // Received mc values
        bool verification_success_;  // Verification result
    };

    void AcceptConnections();
    void HandleAccept(std::shared_ptr<Session> session,
                     const boost::system::error_code& error);

    boost::asio::io_context& io_context_;
    boost::asio::ip::tcp::acceptor acceptor_;
    std::vector<std::shared_ptr<Session>> active_sessions_;
    bool running_;
};

} // namespace cot

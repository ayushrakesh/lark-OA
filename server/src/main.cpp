#include <iostream>
#include <boost/asio.hpp>
#include <signal.h>
#include "cot_server.h"

namespace cot {

std::unique_ptr<COTServer> g_server;

void SignalHandler(int signal) {
    std::cout << "\nReceived signal " << signal << ", shutting down..." << std::endl;
    if (g_server) {
        g_server->Stop();
    }
    exit(0);
}

} // namespace cot

int main(int argc, char* argv[]) {
    try {
        // Set up signal handlers
        signal(SIGINT, cot::SignalHandler);
        signal(SIGTERM, cot::SignalHandler);
        
        // Parse command line arguments
        uint16_t port = 8080;
        if (argc > 1) {
            port = static_cast<uint16_t>(std::atoi(argv[1]));
        }
        
        std::cout << "Starting COT Server on port " << port << std::endl;
        std::cout << "Press Ctrl+C to stop the server" << std::endl;
        
        // Create and start server
        boost::asio::io_context io_context;
        cot::g_server = std::make_unique<cot::COTServer>(io_context, port);
        
        cot::g_server->Start();
        
        // Run the server
        io_context.run();
        
    } catch (std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}

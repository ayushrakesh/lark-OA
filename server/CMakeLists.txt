cmake_minimum_required(VERSION 3.16)
project(COTServer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find required packages
find_package(Boost REQUIRED COMPONENTS system)

# Simplified build without trezor-crypto for testing
# In production, use proper trezor-crypto integration

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# Source files
set(SOURCES
    src/main.cpp
    src/cot_server.cpp
    src/crypto_utils.cpp
    include/cot.pb.c
)

# Header files
set(HEADERS
    include/cot_server.h
    include/crypto_utils.h
    include/cot.pb.h
)

# Create executable
add_executable(cot_server ${SOURCES} ${HEADERS})

# Link libraries
target_link_libraries(cot_server
    ${Boost_LIBRARIES}
    pthread
    crypto
)

# Compiler flags
target_compile_options(cot_server PRIVATE
    -Wall
    -Wextra
    -O2
)

# Include directories for target
target_include_directories(cot_server PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Install target
install(TARGETS cot_server
    RUNTIME DESTINATION bin
)

# Print configuration info
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Boost version: ${Boost_VERSION}")
message(STATUS "Trezor crypto found: ${TREZOR_CRYPTO_FOUND}")
message(STATUS "nanopb found: ${NANOPB_LIBRARY}")

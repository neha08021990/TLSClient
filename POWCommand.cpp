#pragma once
#include <string>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <iostream>
#include <openssl/sha.h>


#include "Command.hpp"

// Helper: Compute SHA1 hex string
inline std::string sha1_hex(const std::string& input) {
    unsigned char hash[SHA_DIGEST_LENGTH];
    SHA1(reinterpret_cast<const unsigned char*>(input.c_str()), input.size(), hash);

    std::ostringstream ss;
    for (int i = 0; i < SHA_DIGEST_LENGTH; ++i)
        ss << std::hex << std::setw(2) << std::setfill('0') << (int)hash[i];
    return ss.str();
}

// --------------------------------------------------------------
// Simple, single-threaded Proof-of-Work solver (for TLS server)
// --------------------------------------------------------------
inline std::string solve_pow(
    const std::string& authdata,
    int difficulty,
    size_t maxNonce = 10'000'000)
{
    const std::string target(difficulty, '0');
    std::cout << "Solving POW (difficulty=" << difficulty << ")...\n";

    auto start = std::chrono::steady_clock::now();

    for (size_t nonce = 0; nonce < maxNonce; ++nonce) {
        std::string candidate = authdata + std::to_string(nonce);
        std::string hash = sha1_hex(candidate);

        if (hash.compare(0, difficulty, target) == 0) {
            auto dur = std::chrono::duration_cast<std::chrono::seconds>(
                std::chrono::steady_clock::now() - start).count();

            std::cout << "POW solved after " << nonce << " tries ("
                << dur << "s)\n";
            return std::to_string(nonce);  // suffix to send to server
        }

        if (nonce % 200000 == 0) {
            std::cout << "Progress: nonce=" << nonce
                << " hash=" << hash.substr(0, 8) << "...\n";
        }
    }

    std::cerr << "POW not solved within " << maxNonce << " attempts!\n";
    return {};  // empty if failed
}


void PowCommand::execute(CommandContext& ctx, const std::string& payload) {
    // Payload format: "<authdata> <difficulty>"
    std::istringstream iss(payload);
    std::string authdata;
    int difficulty = 0;
    iss >> authdata >> difficulty;
    if (authdata.empty() || difficulty <= 0) {
        std::cerr << " Invalid POW command payload: " << payload << "\n";
        return;
    }

    std::string nonce = solve_pow(authdata, difficulty);
    if (!nonce.empty()) {
        ctx.session->writeLine("POW " + nonce + "\n");
    }
}
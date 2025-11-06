#pragma once
#include <openssl/ssl.h>
#include <openssl/err.h>
#include <string>
#include <stdexcept>
#include <iostream>
#include <vector>
#include <mutex>

class TlsSession {
public:
    /// Create a TLS session for given host:port using an existing SSL_CTX
    TlsSession(SSL_CTX* ctx, const std::string& host, int port);
    ~TlsSession();

    /// No copy, allow move
    TlsSession(const TlsSession&) = delete;
    TlsSession& operator=(const TlsSession&) = delete;

    /// Connects and performs SSL handshake
    void connect();

    /// Read/write helpers
    std::string readLine();
    void writeLine(const std::string& line);

private:
    SSL_CTX* ctx_;
    SSL* ssl_ = nullptr;
    int sockfd_ = -1;
    std::string host_;
    int port_;
	std::mutex io_mutex_;  // to serialize SSL_read/SSL_write

    void closeSocket();
};
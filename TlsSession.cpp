

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
#else
#include <arpa/inet.h>     // sockaddr_in, inet_pton
#include <netdb.h>         // getaddrinfo
#include <unistd.h>        // close()
#endif

#include "TlsSession.hpp"

TlsSession::TlsSession(SSL_CTX* ctx, const std::string& host, int port)
	: ctx_(ctx), host_(host), port_(port)
{
#ifdef _WIN32
	WSADATA wsaData;
	int wsaResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (wsaResult != 0) {
		throw std::runtime_error("WSAStartup failed with error: " + std::to_string(wsaResult));
	}
#endif // _WIN32

}
TlsSession::~TlsSession()
{
	if (ssl_) SSL_free(ssl_);
	closeSocket();
#ifdef _WIN32
	WSACleanup();
#endif
}
void TlsSession::closeSocket()
{
    if (sockfd_ != -1) {
#ifdef _WIN32
        closesocket(sockfd_);
#else
        close(sockfd_);
#endif
        sockfd_ = -1;
    }
}
void TlsSession::connect() {
    // Create TCP socket
    sockfd_ = ::socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd_ < 0) throw std::runtime_error("socket() failed");

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port_);
    if (inet_pton(AF_INET, host_.c_str(), &addr.sin_addr) <= 0)
        throw std::runtime_error("inet_pton failed");

    // Connect to server
    if (::connect(sockfd_, (sockaddr*)&addr, sizeof(addr)) < 0)
        throw std::runtime_error("TCP connect() failed");

    // Wrap socket with SSL
    ssl_ = SSL_new(ctx_);
    SSL_set_fd(ssl_, sockfd_);

    if (SSL_connect(ssl_) <= 0)
        throw std::runtime_error("SSL_connect() failed");

    std::cout << std::format(" TLS handshake successful with {} : {} \n",host_ ,port_) ;
}

std::string TlsSession::readLine() {
    char buf[4096];
    int n = SSL_read(ssl_, buf, sizeof(buf) - 1);
    if (n <= 0) return {};
    buf[n] = '\0';
    return std::string(buf);
}

void TlsSession::writeLine(const std::string& line) {
    std::string data = line ;
	std::cout << "[CLIENT] " << data;
    SSL_write(ssl_, data.c_str(), static_cast<int>(data.size()));
}

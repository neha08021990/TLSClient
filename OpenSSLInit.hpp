#pragma once
#include <openssl/ssl.h>
#include <openssl/err.h>
#include <mutex>
#include <stdexcept>

class OpenSSLInit {
public:
	static OpenSSLInit& getInstance() {
		static OpenSSLInit instance;
		return instance;
	}

	// Convenience: make a client SSL_CTX (TLS v1.2+), load certs/keys/CA, set verify mode
    SSL_CTX* make_client_ctx(const char* client_crt,
        const char* client_key,
        const char* ca_crt,
        bool require_peer_cert = true) {
        const SSL_METHOD* method = TLS_client_method();
        SSL_CTX* ctx = SSL_CTX_new(method);
        if (!ctx) throw_openssl("SSL_CTX_new");

        // Load client certificate and key
        if (SSL_CTX_use_certificate_file(ctx, client_crt, SSL_FILETYPE_PEM) <= 0)
            throw_and_free(ctx, "SSL_CTX_use_certificate_file");
        if (SSL_CTX_use_PrivateKey_file(ctx, client_key, SSL_FILETYPE_PEM) <= 0)
            throw_and_free(ctx, "SSL_CTX_use_PrivateKey_file");
        if (!SSL_CTX_check_private_key(ctx))
            throw_and_free(ctx, "SSL_CTX_check_private_key");

        // Load CA for peer verification
        if (SSL_CTX_load_verify_locations(ctx, ca_crt, nullptr) <= 0)
            throw_and_free(ctx, "SSL_CTX_load_verify_locations");

        // Enforce certificate verification if requested
        if (require_peer_cert) {
            SSL_CTX_set_verify(ctx, SSL_VERIFY_PEER, nullptr);
            SSL_CTX_set_verify_depth(ctx, 4);
        }

        // Reasonable ciphers (OpenSSL 3 profiles)
        // Optional: you can tune; this is safe default for client
        SSL_CTX_set_min_proto_version(ctx, TLS1_2_VERSION);
        return ctx;
    }

    // Helper to print the last OpenSSL error stack (optional)
    static void print_errors() {
        ERR_print_errors_fp(stderr);
    }
private:
    // Throws a std::runtime_error with the latest OpenSSL error string
    static void throw_openssl(const char* msg) {
        char buf[256];
        unsigned long err = ERR_get_error();
        ERR_error_string_n(err, buf, sizeof(buf));
        throw std::runtime_error(std::string(msg) + ": " + buf);
    }

    // Helper to free SSL_CTX and throw
    static void throw_and_free(SSL_CTX* ctx, const char* msg) {
        SSL_CTX_free(ctx);
        throw_openssl(msg);
    }

    ~OpenSSLInit() {}
    OpenSSLInit(const OpenSSLInit&) = delete;
    OpenSSLInit& operator=(const OpenSSLInit&) = delete;

    OpenSSLInit() {
        // OpenSSL 1.1+ auto-inits a lot, but this is fine and explicit:
        if (OPENSSL_init_ssl(0, nullptr) != 1) {
            throw std::runtime_error("OPENSSL_init_ssl failed");
        }
        // Load human-readable error strings (useful while developing)
        ERR_load_crypto_strings();
        SSL_load_error_strings();
        // No need to call OPENSSL_cleanup() for OpenSSL 3 (safe to skip).
    }

};
// TLSClient.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <format>
#include <filesystem>
#include <algorithm>

#include "OpenSSLInit.hpp"
#include "TlsSession.hpp"
#include "ConfigLoader.hpp"
#include "CommandBus.hpp"
#include "Command.hpp"

namespace fs = std::filesystem;

int main() {


    try {
        std::cout << " Starting TLS Client...\n";

        // ------------------------------------------------------------------
        // 1️. Load configuration (server + certs + identity)
        // ------------------------------------------------------------------
        auto cfg = loadConfig("config.json");
        std::cout << " Configuration loaded successfully.\n";

        std::cout << std::format("\n   Server: {} : {} ",cfg.host ,cfg.port );
        std::cout << std::format("\n   Cert:   {}" , cfg.client_crt);
        std::cout << std::format("\n   Key:    {}" , cfg.client_key);
        std::cout << std::format("\n   CA:     {}" , cfg.ca_crt  );

        // ------------------------------------------------------------------
        // 2️. Initialize OpenSSL 
        // ------------------------------------------------------------------
		SSL_CTX* ctx = OpenSSLInit::getInstance().make_client_ctx(
            cfg.client_crt.c_str(),
            cfg.client_key.c_str(),
            cfg.ca_crt.c_str()
        );

        // ------------------------------------------------------------------
        // 4️. Connect to the server via TLS
        // ------------------------------------------------------------------
        auto session = std::make_shared<TlsSession>(ctx, cfg.host, cfg.port);
        session->connect();
        std::cout << "TLS handshake successful!\n";

		// ------------------------------------------------------------------
        
        CommandContext cctx{ session,cfg };
        CommandBus bus;

		bus.registerCommand("HELO", std::make_unique<HeloCommand>());
		bus.registerCommand("END", std::make_unique<EndCommand>());
		bus.registerCommand("POW", std::make_unique<PowCommand>());
		bus.registerCommand("Name", std::make_unique<NameCommand>());
		bus.registerCommand("Email", std::make_unique<EmailCommand>());
		bus.registerCommand("Skype", std::make_unique<SkypeCommand>());
		bus.registerCommand("Birthdate", std::make_unique<BirthdateCommand>());
		bus.registerCommand("Country", std::make_unique<CountryCommand>());
		bus.registerCommand("Address", std::make_unique<AddressCommand>());

   
        for (;;) {
            std::string line = session->readLine();
            if (line.empty()) continue;     // or handle disconnects
            line.erase(std::remove(line.begin(), line.end(), '\r'), line.end());
            line.erase(std::remove(line.begin(), line.end(), '\n'), line.end());
            // Normalize (strip \r\n already done in your session)
            // If server sends "POW <auth> <difficulty>", dispatcher gets verb="POW" payload="<auth> <difficulty>"
            bus.dispatchLine(line, cctx);
            if (line.rfind("END", 0) == 0) break; // stop after acknowledging END
        }  
        
        SSL_CTX_free(ctx);
        return 0;
    }
    catch (const std::exception& ex) {
        std::cerr << " Exception: " << ex.what() << "\n";
        return 1;
    }
    
}

// Config/ConfigLoader.hpp
#pragma once
#include <nlohmann/json.hpp>
#include <filesystem>
#include <fstream>
#include <string>

namespace fs = std::filesystem;
struct ConfigLoader {
    std::string host;
    int port;
    std::string client_crt, client_key, ca_crt;
    nlohmann::json identity;
};

inline ConfigLoader loadConfig(const std::filesystem::path & path) {
    if(!std::filesystem::exists(path))
        throw std::runtime_error("Config file not found: " + path.string());

    std::ifstream Config_file(path);
    if (!Config_file) throw std::runtime_error("Cannot open config: " + path.string());

    nlohmann::json j; Config_file >> j;
    ConfigLoader cfg;
    try {
        cfg.host = j.at("server").at("host").get<std::string>();
        cfg.port = j.at("server").at("port").get<int>();
        cfg.client_crt = j.at("certificates").at("client_crt").get<std::string>();
        cfg.client_key = j.at("certificates").at("client_key").get<std::string>();
        cfg.ca_crt = j.at("certificates").at("ca_crt").get<std::string>();
        cfg.identity = j.at("identity");
    }
    catch (const std::exception& e) {
        throw std::runtime_error(std::string("Invalid config schema: ") + e.what());
    }
    // Inline validation: make sure cert files exist
    auto check = [&](const fs::path& p, const char* what) {
        if (!fs::exists(p)) {
            throw std::runtime_error(std::string(what) + " not found: " + p.string());
        }
        };
    check(cfg.client_crt, "client_crt");
    check(cfg.client_key, "client_key");
    check(cfg.ca_crt, "ca_crt");
    
    
    return cfg;
}

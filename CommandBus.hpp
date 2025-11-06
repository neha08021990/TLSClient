#pragma once
#include <unordered_map>
#include <memory>
#include <string>
#include <iostream>
#include "ICommand.hpp"

class CommandBus {
public :
    void registerCommand(const std::string& verb, std::unique_ptr<ICommand> cmd) {
        registry_[verb] = std::move(cmd);
    }
    // Parses a raw line: first token = verb, rest = payload
    void dispatchLine(const std::string& line, CommandContext& ctx) {
        auto [verb, payload] = splitOnce(line);
        dispatch(verb, ctx, payload);
    }

    void dispatch(const std::string& verb, CommandContext& ctx, const std::string& payload) {
        auto it = registry_.find(verb);
        if (it != registry_.end()) {
            it->second->execute(ctx, payload);
        }
        else {
            std::cout << " Unknown command: " << verb << "\n";
        }
    }

private :
    std::unordered_map<std::string, std::unique_ptr<ICommand>> registry_;
    static std::pair<std::string, std::string> splitOnce(const std::string& s) {
        auto pos = s.find(' ');
        if (pos == std::string::npos) return { s, "" };
        return { s.substr(0, pos), s.substr(pos + 1) };
    }
};
#define NOMINMAX
#include <Windows.h>
#include <thread>
#include <atomic>
#include <vector>
#include <mutex>
#include <algorithm>
#include <sstream>
#include <iostream>
#include <iomanip>
#include "Command.hpp"

void HeloCommand::execute(CommandContext& ctx, const std::string& /*payload*/) {
    std::cout << "HELO -> replying EHLO\n";
    ctx.session->writeLine("EHLO\n"); 
}

void EndCommand::execute(CommandContext& ctx, const std::string& /*payload*/) {
    std::cout << "END -> replying OK and will exit\n";
    ctx.session->writeLine("OK\n");
}

void NameCommand::execute(CommandContext& ctx, const std::string&) {
    std::string reply = ctx.cfg.identity["name"];
    std::cout << "Name -> replying: " << reply << "\n";
    ctx.session->writeLine(reply + "\n");
}

void EmailCommand::execute(CommandContext& ctx, const std::string&){
    if (!ctx.cfg.identity["emails"].empty()) {
        std::string reply = ctx.cfg.identity["emails"][0];
        std::cout << "Email -> replying: " << reply << "\n";
        ctx.session->writeLine(reply + "\n");
    }
}

void SkypeCommand::execute(CommandContext& ctx, const std::string&)  {
    std::string reply = ctx.cfg.identity["skype"];
    std::cout << "Skype -> replying: " << reply << "\n";
    ctx.session->writeLine(reply + "\n");
}

void BirthdateCommand::execute(CommandContext& ctx, const std::string&) {
    std::string reply = ctx.cfg.identity["birthdate"];
    std::cout << "Birthdate -> replying: " << reply << "\n";
    ctx.session->writeLine(reply + "\n");
}

void CountryCommand::execute(CommandContext& ctx, const std::string&)  {
    std::string reply = ctx.cfg.identity["country"];
    std::cout << "Country -> replying: " << reply << "\n";
    ctx.session->writeLine(reply + "\n");
}

void AddressCommand::execute(CommandContext& ctx, const std::string&)  {
    std::ostringstream oss;
    for (const auto& part : ctx.cfg.identity["address"])
        oss << part.get<std::string>() << ", ";
    std::string reply = oss.str();
    if (!reply.empty()) reply.erase(reply.size() - 2); // trim ", "
    std::cout << "Address -> replying: " << reply << "\n";
    ctx.session->writeLine(reply + "\n");
}


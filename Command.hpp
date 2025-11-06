#pragma once
#include <iostream>
#include <vector>
#include <algorithm>
#include <openssl/sha.h>
#include <sstream>
#include <iomanip>
#include <random>
#include "ICommand.hpp"

// Keep these tiny and all in one file if you like:
struct HeloCommand final : ICommand {
    void execute(CommandContext& ctx, const std::string& payload) override;
};

struct EndCommand final : ICommand {
    void execute(CommandContext& ctx, const std::string& payload) override;
};

struct PowCommand final : ICommand {
    void execute(CommandContext& ctx, const std::string& payload) override;
};

struct NameCommand : ICommand {
    void execute(CommandContext& ctx, const std::string& payload) override;
};

struct EmailCommand : ICommand {
    void execute(CommandContext& ctx, const std::string& payload) override;
};

struct SkypeCommand : ICommand {
    void execute(CommandContext& ctx, const std::string& payload) override;
};

struct BirthdateCommand : ICommand {
    void execute(CommandContext& ctx, const std::string& payload) override;
};

struct CountryCommand : ICommand {
    void execute(CommandContext& ctx, const std::string& payload) override;
};

struct AddressCommand : ICommand {
    void execute(CommandContext& ctx, const std::string& payload) override;
};
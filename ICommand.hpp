#pragma once
#include <string>
#include <memory>

#include "ConfigLoader.hpp"
#include "TlsSession.hpp"

struct CommandContext {
    std::shared_ptr<TlsSession> session;
    ConfigLoader cfg;
    // add config, logger, identity, etc. later as needed
};

struct ICommand {
    virtual ~ICommand() = default;
    virtual void execute(CommandContext& ctx, const std::string& payload) = 0;
};

;
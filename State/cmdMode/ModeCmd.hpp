#pragma once

#include "../Channel/Channel.hpp"
#include "../client/Client.hpp"
#include "ACmd.hpp"
#include "Server.hpp"

/// errors check later
#define ERR_NOSUCHNICK "401"
#define ERR_NOSUCHCHANNEL "403"
#define ERR_NOTONCHANNEL "442"
#define ERR_CHANOPRIVSNEEDED "482"
#define ERR_NEEDMOREPARAMS "461"
#define ERR_UNKNOWNMODE "472"


struct ModeOperation 
{
    char action;
    char flag;          
    std::string param;
};

class Client;
class Channel;
class Server;

struct cmdCtx
{
    Client *client;
    std::string cmdName;
    std::vector<std::string> params;
    std::string lastArg;
};

class ModeCmd : public ACmd
{
    private:
        /* data */
    public:
        ModeCmd(Server &Server);
        void execute(cmdCtx &ctx);
        bool Validation(cmdCtx &ctx, Channel *channel);
        bool dispatchOperation(cmdCtx &ctx, Channel *channel, ModeOperation &op);
};

void handleInviteOnly(Channel *channel, char action);

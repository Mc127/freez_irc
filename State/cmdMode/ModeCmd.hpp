#pragma once

#include "../Channel/Channel.hpp"
#include "../client/Client.hpp"
#include "ACmd.hpp"
#include "Server.hpp"

/// errors check later
#define ERR_NOSUCHCHANNEL "403"
#define ERR_NOTONCHANNEL "442"
#define ERR_CHANOPRIVSNEEDED "482"
#define ERR_NEEDMOREPARAMS "461"

struct cmdCtx
{
    Client *client;
    std::string cmdName;
    std::vector<std::string> params;
    std::string lastArg;
};

struct ModeOperation 
{
    char action;        
    char flag;          
    std::string param;
};

class Client;
class Channel;
class Server;

class ModeCmd : public ACmd
{
    private:
        /* data */
    public:
        ModeCmd(Server &Server);
        void execute(cmdCtx &ctx);
        bool Validation(cmdCtx &ctx, Channel *channel);
};

/*#pragma once

#include <vector>
#include <string>
#include <sstream>

class Server{};
class Client{};




class ACmd
{
    protected:
        Server &server;
        bool reqRegister;

    public:
        static std::vector<std::string> split(std::string &str, char del);
        ACmd(Server &server, bool reqRegister);
        virtual void execute(cmdCtx &ctx) = 0;
        std::string numeric(Client &client, char *code, const std::string &params, const std::string &message);
        std::string message(Client &client, const std::string &command, const std::string &params);
};*/
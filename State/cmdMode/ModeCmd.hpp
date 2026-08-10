#pragma once

#include "ACmd.hpp"
#include "../Channel/Channel.hpp"
#include "../client/Client.hpp"


struct cmdCtx
{
    Client *client;
    std::string cmdName;
    std::vector<std::string> params;
    std::string lastArg;
};

class Client;
class Channel;

class ModeCmd : public ACmd
{
    private:
        /* data */
    public:
        ModeCmd(Server &Server);
        void execute(cmdCtx &ctx);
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
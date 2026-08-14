#include "ModeCmd.hpp"

ModeCmd::ModeCmd(Server &Server):ACmd(Server, true){}

bool ModeCmd::Validation(cmdCtx &ctx, Channel *channel)
{
    if (!channel)
    {
        numeric(*ctx.client, ERR_NOSUCHCHANNEL, ctx.params[0], "No such a Channel");
        return false;
    }
    if (!channel->isMember(ctx.client))
    {
        numeric(*ctx.client, ERR_NOTONCHANNEL, ctx.params[0], "You're not on that channel");
        return false;
    }
    if (!channel->isOperator(ctx.client))
    {
        numeric(*ctx.client, ERR_CHANOPRIVSNEEDED, ctx.params[0], "You're not channel operator");
        return false;
    }
    return true;
}
// modeString +oi-l ||| aben 50
std::vector<ModeOperation>  parseModes(const std::string &modeString, const std::vector<std::string> &params)
{
    std::vector<ModeOperation> mode;
    int i = 0, k = 0;
    char currAction = '+';

    while (i < modeString.size())
    {
        if (modeString[i] == '-' || modeString[i] == '+')
        {
            currAction = modeString[i++];
            continue;
        }

        ModeOperation ModeOp;
        ModeOp.action = currAction;
        ModeOp.flag = modeString[i];
        if (ModeOp.flag == 'o' || ModeOp.flag == 'k' || ModeOp.flag == 'l') 
        {
            if (k < params.size())
                ModeOp.param = params[k++];
            else
                ModeOp.param.clear();
        }
        mode.push_back(ModeOp);
        i++;
    }
    return mode;
}

void handleInviteOnly(Channel *channel, char action)
{
    if (action == '+')
        channel->setInviteOnly(true);
    else
        channel->setInviteOnly(false);
}

void handleTopicRestriction(Channel *channel, char action)
{
    if (action == '+')
        channel->setTopicRestricted(true);
    else
        channel->setTopicRestricted(false);
}

void handleChannelKey(Channel *channel, char action, std::string params)
{
    if (action == '+')
        channel->setKey(params);
    else
        channel->removeKey();
}

void handleUserLimit(Channel *channel, char action, size_t limit)
{
    if (action == '+')
        channel->setLimit(limit);
    else
        channel->removeLimit();
}

void handleOperatorPrivilege(Channel *channel, char action , Client *TargetClient)
{
    if (action == '+')
        channel->addOperator(TargetClient);
    else
        channel->removeOperator(TargetClient);
}
bool ModeCmd::dispatchOperation(cmdCtx &ctx, Channel *channel, ModeOperation &op)
{
    if (op.flag == 'i')
        return (handleInviteOnly(channel, op.action), true);
    else if (op.flag == 't')
        return (handleTopicRestriction(channel, op.action), true);
    else if (op.flag == 'k')
    {
        if (!op.param.empty())
            return (handleChannelKey(channel, op.action, op.param), true);
        else
            numeric(*ctx.client, ERR_NEEDMOREPARAMS, ctx.params[0], "Need More params");
    }
    else if (op.flag == 'l')
    {
        if (!op.param.empty())
            return (handleUserLimit(channel, op.action, static_cast<size_t>(std::stoi(op.param))), true);
        else
            numeric(*ctx.client, ERR_NEEDMOREPARAMS, ctx.params[0], "Need More params");
    }
    else if (op.flag == 'o')
    {
        if (!op.param.empty())
        {
            Client *client = server.findClient(op.param);
            if (!client)
                numeric(*ctx.client, ERR_NOSUCHNICK, op.param, "No such nick");
            else if (!channel->isOperator(ctx.client))
                numeric(*ctx.client, ERR_CHANOPRIVSNEEDED, ctx.params[0], "You're not channel operator");
            else
                return (handleOperatorPrivilege(channel, op.action, client), true);
        }
        else
            numeric(*ctx.client, ERR_NEEDMOREPARAMS, ctx.params[0], "Need more params");
    }
    else
        numeric(*ctx.client, ERR_UNKNOWNMODE, &op.flag, "is unknown mode char");
    return false;
}

void broadcastModeChange(Channel *channel, cmdCtx &ctx, std::vector<ModeOperation> &operation_aplied)
{
    std::string message(":" + ctx.client->getNickname() + " MODE " + channel->getName());
    std::string ModeFlags;
    char CurrAction = 0;
    std::string params;

    ModeFlags.clear();
    for (size_t i = 0; i < operation_aplied.size(); i++)
    {
        if (CurrAction != operation_aplied[i].action)
            CurrAction = operation_aplied[i].action;
        if (ModeFlags.empty() || CurrAction != operation_aplied[i].action)
            ModeFlags.push_back(CurrAction);
        ModeFlags.push_back(operation_aplied[i].flag);
        if (!operation_aplied[i].param.empty())
            params += " " +operation_aplied[i].param;
    }
    message += " " + ModeFlags + " " + params;
    channel->broadcast(message);
}

void ModeCmd::execute(cmdCtx &ctx)
{
    Channel *channel = server.findChannel(ctx.params[0]);
    if (!Validation(ctx, channel))
        return;
    std::vector<std::string> params(ctx.params.begin() + 2, ctx.params.end());
    std::vector<ModeOperation> mode_operation = parseModes(ctx.params[1], params);
    std::vector<ModeOperation> operation_aplied;
    for (size_t i = 0; i < mode_operation.size(); i++)
    {
        if (dispatchOperation(ctx, channel, mode_operation[i]))
            operation_aplied.push_back(mode_operation[i]);
    }
    broadcastModeChange(channel, ctx, operation_aplied);
    //
}// continue and parseModes(ctx.params[1], params); check it 


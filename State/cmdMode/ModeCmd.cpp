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
// modeString +oil ||| aben 50
std::vector<ModeOperation>  parseModes(const std::string &modeString, const std::vector<std::string> &params)
{
    std::vector<ModeOperation> mode;
    int i = 0, k = 0;

    while (i < modeString.size())
    {
        ModeOperation ModeOp;
        if (modeString[i] == '-' || modeString[i] == '+')
        {
            ModeOp.action = modeString[i];
            i++;
            continue;
        }
        ModeOp.flag = modeString[i];
        if (ModeOp.flag == 'o' || ModeOp.flag == 'k' || ModeOp.flag == 'l') 
        {
            if (k < params.size())
            {
                ModeOp.param = params[k];
                k++;
            }
            else
                ModeOp.param.clear();
        }
        mode.push_back(ModeOp);
        i++;
    }
    return mode;
}

void ModeCmd::execute(cmdCtx &ctx)
{
    Channel *channel = server.findChannel(ctx.params[0]);
    if (!Validation(ctx, channel))
        return;
    std::vector<std::string> params(ctx.params.begin() + 2, ctx.params.end());
    parseModes(ctx.params[1], params);
}// continue and parseModes(ctx.params[1], params); check it 

// if (ctx.params[1] == "-")
// {
//     if (ctx.params[2] == "i")
//         channel->setInviteOnly(false);
//     else if (ctx.params[2] == "t")
//         channel->setTopicRestricted(false);
//     else if (ctx.params[2] == "k")
//         channel->removeKey();
//     else if (ctx.params[2] == "o")
//         channel->removeOperator(ctx.client);
//     else if (ctx.params[2] == "l")
//         channel->removeLimit();
// }
// else if (ctx.params[1] == "+")
// {
//     if (ctx.params[2] == "i")
//         channel->setInviteOnly(true);
//     else if (ctx.params[2] == "t")
//         channel->setTopicRestricted(true);
//     else if (ctx.params[2] == "k")
//         channel->setKey(ctx.params[3]);
//     else if (ctx.params[2] == "o")
//         channel->addOperator(ctx.client);
//     else if (ctx.params[2] == "l")
//         channel->setLimit(static_cast<size_t>(std::strtol(ctx.params[3].c_str(), NULL, 10)));
// }
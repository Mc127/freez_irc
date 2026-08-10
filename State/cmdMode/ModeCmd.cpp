#include "ModeCmd.hpp"
// /MODE #SS +i 
ModeCmd::ModeCmd(Server &Server):ACmd(Server, true){}

void ModeCmd::execute(cmdCtx &ctx)
{
    Channel *channe = server.findChannel(ctx.params[0]);
    
    if (ctx.params[1] == '-')
    {
        if (ctx.params[2] == 'i')
        {

        }
        else if (ctx.params[2] == 't')
        {

        }
        else if (ctx.params[2] == 'k')
        {

        }
        else if (ctx.params[2] == 'o')
        {

        }        
        else if (ctx.params[2] == 'l')
        {

        }

    }
    else if (ctx.params[1] == '+')
    {
        if (ctx.params[2] == 'i')
        {

        }
        else if (ctx.params[2] == 't')
        {

        }
        else if (ctx.params[2] == 'k')
        {

        }
        else if (ctx.params[2] == 'o')
        {

        }        
        else if (ctx.params[2] == 'l')
        {

        }
    }
}
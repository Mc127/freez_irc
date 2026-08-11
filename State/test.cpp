#include <iostream>
#include <vector>

struct ModeOperation 
{
    char action;        
    char flag;          
    std::string param;
};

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

int main()
{
    const std::string s("+i-o-l");
    std::vector<std::string> params;
    params.push_back(std::string("aben"));
    params.push_back(std::string("50"));

    std::vector<ModeOperation> m = parseModes(s, params);
    for (size_t i = 0; i < m.size(); i++)
    {
        std::cout << "| action : " << m[i].action << " | flag : " << m[i].flag << " | param : " << m[i].param << "\n";
    }

    return 0;
}
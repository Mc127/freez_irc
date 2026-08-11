#include "Client.hpp"

Client::Client():_fd(-1)
{
}

Client::Client(int fd):_fd(fd)
{
}


/////// Setters //////////
void Client::setNickname(const std::string &nick)
{
    _nickname = nick;
}
void Client::setUsername(const std::string &user)
{
    _username = user;
}
void Client::setRealname(const std::string &realname)
{
    _realname = realname;
}
void Client::setHostname(const std::string &hostname)
{
    _hostname = hostname;
}
void Client::setRegistered(bool value)
{
    _registered = value;
}
void Client::setPassAccepted(bool value)
{
    _passAccepted = value;
}
//////////// Getters ///////////

int Client::getFd() const
{
    return _fd;
}

const std::string &Client::getNickname() const
{
    return _nickname;
}
const std::string &Client::getUsername() const
{
    return _username;
}
const std::string &Client::getRealname() const
{
    return _realname;
}
const std::string &Client::getHostname() const
{
    return _hostname;
}

bool Client::isRegistered() const
{
    return _registered;
}
bool Client::passAccepted() const
{
    return _passAccepted;
}

const std::vector<Channel*> &Client::getChannels() const
{
    return _channels;
}

const std::string &Client::getRecvBuffer() const
{
    return _recvBuffer;
}
const std::string &Client::getSendBuffer() const
{
    return _sendBuffer;
}

void Client::joinChannel(Channel &channel)
{
    this->_channels.push_back(&channel);
}

void Client::leaveChannel(Channel &channel)
{
    std::vector<Channel*>::iterator it = std::find(_channels.begin(), _channels.end(), &channel);
    if (it != _channels.end())
        this->_channels.erase(it);
}

void Client::appendRecvBuffer(const std::string &data)
{
    _recvBuffer += data;
}
void Client::appendSendBuffer(const std::string &data)
{
    _sendBuffer += data;
}

void Client::clearSendBuffer()
{
    _sendBuffer.clear();
}

bool Client::getNextCommand(std::string &command)
{
    size_t pos = _recvBuffer.find("\r\n");
    if (pos == std::string::npos)
        return false;
    command = _recvBuffer.substr(0, pos);
    _recvBuffer.erase(0, pos + 2); // + 2 for \r\n
    return true;
}

bool Client::isInChannel(const std::string &name) const
{
    std::vector<Channel*>::const_iterator it = _channels.begin();
    for(; it != _channels.end(); ++it)
    {
        if ((*it)->getName() == name)
            return true;
    }
    return false;
}

Channel* Client::findChannel(const std::string &name) const
{
    std::vector<Channel*>::const_iterator it = _channels.begin();
    for(; it != _channels.end(); ++it)
    {
        if ((*it)->getName() == name)
            return *it;
    }
    return NULL;
}

Client::~Client()
{
    if (_fd != -1)
        close(_fd);
}
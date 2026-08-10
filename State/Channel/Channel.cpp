#include "Channel.hpp"

Channel::Channel() : _limit(0), _inviteOnly(false), _topicRestricted(false)
{
    _key.clear();
}

Channel::Channel(const std::string &name):_name(name), _limit(0), _inviteOnly(false), _topicRestricted(false)
{
}

Channel::~Channel()
{
}

void Channel::setTopic(const std::string &topic)
{
    _topic = topic;
}

void Channel::setInviteOnly(bool value)
{
    _inviteOnly = value;
}

void Channel::setTopicRestricted(bool value)
{
    _topicRestricted = value;
}

void Channel::setKey(const std::string &key)
{
    _key = key;
}
void Channel::setLimit(size_t limit)
{
    _limit = limit;
}

void Channel::removeKey()
{
    _key.clear();
}

void Channel::removeLimit()
{
    _limit = 0;
}


/////////// Member Management ////////////
void Channel::addMember(Client *client)
{
	_members.push_back(client);
	_membersByNick.insert(std::make_pair(client->getNickname(), client));
	_membersByFd.insert(std::make_pair(client->getFd(), client));
}

void Channel::removeMember(Client *client)
{
	std::vector<Client*>::iterator it = std::find(_members.begin(), _members.end(), client);
    if (it != _members.end())
	    _members.erase(it);
	std::map<std::string, Client*>::iterator NickIt = _membersByNick.find(client->getNickname());
    if (NickIt != _membersByNick.end())
	    _membersByNick.erase(NickIt);
	std::map<int, Client*>::iterator Fdit = _membersByFd.find(client->getFd());
    if (Fdit != _membersByFd.end())
	    _membersByFd.erase(Fdit);
}

void Channel::addOperator(Client *client)
{
	_operators.push_back(client);
}

void Channel::removeOperator(Client *client)
{
	std::vector<Client*>::iterator it = std::find(_operators.begin(), _operators.end(), client);
    if (it != _operators.end())
	    _operators.erase(it);
}

void Channel::addInvited(Client *client)
{
	_invited.push_back(client);
}

void Channel::removeInvited(Client *client)
{
	std::vector<Client*>::iterator it = std::find(_invited.begin(), _invited.end(), client);
    if (it != _invited.end())
	    _invited.erase(it);
}
/////////// Member Management ////////////

bool Channel::inviteOnly() const
{
    if (_inviteOnly)
        return true;
    return false;
}

bool Channel::topicRestricted() const
{
    if (_topicRestricted)
        return true;
    return false;
}

bool Channel::hasKey() const
{
    if (_key.empty())
        return false;
    return true;
}

bool Channel::hasLimit() const
{
    if (_limit != 0)
        return true;
    return false;
}

const std::string &Channel::getKey() const
{
    return _key;
}

size_t Channel::getLimit() const
{
    return _limit;
}

bool Channel::empty() const
{
    if (_members.size() == 0)
        return true;
    return false;
}

size_t Channel::size() const
{
    return _members.size();
}

bool Channel::isMember(Client *client) const
{
    if (std::find(_members.begin(), _members.end(), client) != _members.end())
        return true;
    return false;
}

bool Channel::isOperator(Client *client) const
{
    if (std::find(_operators.begin(), _operators.end(), client) != _operators.end())
        return true;
    return false;
}

bool Channel::isInvited(Client *client) const
{
    if (std::find(_invited.begin(), _invited.end(), client) != _invited.end())
        return true;
    return false;
}

const std::string &Channel::getName() const 
{
    return _name;
}

// find fnction///////
Client *Channel::findMember(const std::string &nick) const
{
	std::map<std::string, Client*>::const_iterator it = _membersByNick.find(nick);
	if (it != _membersByNick.end())
		return it->second;
	return NULL;
}

Client *Channel::findMember(int fd) const
{
	std::map<int, Client*>::const_iterator it = _membersByFd.find(fd);
	if (it != _membersByFd.end())
		return it->second;
	return NULL;
}


void Channel::broadcast(const std::string &message)
{
    std::vector<Client*>::const_iterator it = _members.begin();
    for (; it != _members.end(); ++it)
    {
        (*it)->appendSendBuffer(message);
    }
}
#ifndef REDDIS_COMMAND_H
#define REDDIS_COMMAND_H

#include <string>
#include <vector>

struct RedisCommand
{
    std::string name;
    std::vector<std::string> args;
};

#endif
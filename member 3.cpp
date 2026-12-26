#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include<fstream>

using namespace std;

//member 3 handing error

//check wether a command has a semicolon

bool hasSemicolan(string command)
{
    size_t position = command.find_last_not_of("\t\r\n ");

    if (position == string ::npos)
    {
        return false;
    }
    return command[position] == ';';
}

//check wether a value is an integer
bool isInteger(string value)
{
    stringstream ss(value);
    int number;
    char extra;

    if (!(ss >>number))
    return false;

    if (ss >> extra)
    return false;

    return true;
}
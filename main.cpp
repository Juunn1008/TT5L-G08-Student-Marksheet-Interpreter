#include <fstream>
#include <iostream>
#include <string>
#include <filesystem>

using namespace std;

ofstream outFile;

void show(string text)
{
    cout << text << endl;
    if (outFile.is_open())
    {
        outFile << text << endl;
    }
}

string trim(string s)
{
    string spaces = " \t\r\n";
    int start = s.find_first_not_of(spaces);
    if (start == -1)
    {
        return "";
    }
    int end = s.find_last_not_of(spaces);
    return s.substr(start, end - start + 1);
}

// check the first word and keep what comes after it
bool startsWith(string text, string word, string &rest)
{
    if (text.find(word) != 0)
    {
        return false;
    }
    rest = trim(text.substr(word.length()));
    return true;
}

void runCommand(string command, string inputName)
{
    string rest;
    show("> " + command + ";");

    for (char &c : command)
    {
        if (c == '\n')
            c = ' ';
    }

    if (startsWith(command, "CREATE FILE ", rest))
    {
        outFile.close();
        outFile.open(rest);
        if (!outFile.is_open())
        {
            cout << "Could not create " << rest << endl;
        }
    }
    else if (command == "MARKBOOKS")
    {
        show(filesystem::absolute(inputName).string());
    }
    else if (command != "")
    {
        show("[Error] Unknown command: " + command);
    }
}

int main()
{
    string inputName = "fileInput.ms";
    ifstream inFile(inputName);

    if (!inFile.is_open())
    {
        cout << "Could not open " << inputName << endl;
        return 1;
    }

    string line;
    string waiting = "";

    while (getline(inFile, line))
    {
        waiting += trim(line) + "\n";

        while (waiting.find(";") != string::npos)
        {
            int semi = waiting.find(';');
            runCommand(trim(waiting.substr(0, semi)), inputName);
            waiting = waiting.substr(semi + 1);
        }
    }

    return 0;
}

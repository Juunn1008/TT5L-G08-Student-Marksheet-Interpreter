#include <fstream>
#include <iostream>
#include <string>
#include <filesystem>
#include <vector>

using namespace std;

ofstream outFile;

struct Column
{
    string name;
    string type;
};

struct Marksheet
{
    string name;
    vector<Column> columns;
    vector<vector<string>> rows;
};

Marksheet sheet;
bool hasSheet = false;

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

string removeQuotes(string s) // make "abc" to abc
{
    s = trim(s);
    int length = s.length();
    if (length >= 2 && s[0] == '"' && s[length - 1] == '"')
    {
        return s.substr(1, length - 2);
    }
    return s;
}

vector<string> split(string s) // split every comma and add it into a list but not the comma between ""
{
    vector<string> parts;
    string current = "";
    bool insideQuotes = false;
    s += ',';

    for (char c : s)
    {
        if (c == '"')
            insideQuotes = !insideQuotes;

        if (c == ',' && !insideQuotes)
        {
            current = trim(current);
            if (current != "")
                parts.push_back(current);
            current = "";
        }
        else
        {
            current += c;
        }
    }
    return parts;
}

void createSheet(string text)
{
    int openParen = text.find('(');
    int openBrace = text.find('{');
    int closeBrace = text.find('}');

    if (openParen == -1 || openBrace < openParen || closeBrace < openBrace)
    {
        show("[Error] Invalid CREATE MARKSHEET syntax");
        return;
    }

    vector<string> entries = split(text.substr(openBrace + 1, closeBrace - openBrace - 1));
    if (entries.size() > 10)
    {
        show("[Error] Maximum of 10 columns allowed");
        return;
    }

    Marksheet newSheet;
    newSheet.name = trim(text.substr(0, openParen));

    for (string entry : entries)
    {
        int colon = entry.find(':');
        if (colon == -1)
            continue;
        Column col;
        col.name = removeQuotes(entry.substr(0, colon));
        col.type = removeQuotes(entry.substr(colon + 1));

        if (col.type != "str" && col.type != "int")
        {
            show("[Error] Unsupported column type: " + col.type);
            return;
        }
        newSheet.columns.push_back(col);
    }
    sheet = newSheet;
    hasSheet = true;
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
    else if (startsWith(command, "CREATE MARKSHEET ", rest))
    {
        createSheet(rest);
    }
    else if (command == "MARKSHEETS")
    {
        if (hasSheet)
            show(sheet.name);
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

#include <fstream>
#include <iostream>
#include <string>

using namespace std;

int main()
{
    string filename = "fileInput.ms";
    ifstream in(filename);

    if (!in.is_open())
    {
        cout << "Could not open " << filename << endl;
        return 1;
    }
    string line;
    int lineNumber = 1;
    while (getline(in, line))
    {
        cout << lineNumber << ": " << line << endl;
        lineNumber++;
    }
    return 0;
}

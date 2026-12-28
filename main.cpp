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
        cout << "Could not open " << filename << "\n";
        return 1;
    }

    ofstream out;
    string stmt;
    string line;

    while (getline(in, line))
    {
        // Remove Windows carriage return if present
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }

        if (!stmt.empty())
        {
            stmt += " ";
        }
        stmt += line;

        if (stmt.find(';') != string::npos)
        {
            // Cut off everything from ';' onward
            size_t semi = stmt.find(';');
            string clean = stmt.substr(0, semi);

            // Remove leading spaces
            while (!clean.empty() && clean.front() == ' ')
            {
                clean.erase(clean.begin());
            }
            // Remove trailing spaces
            while (!clean.empty() && clean.back() == ' ')
            {
                clean.pop_back();
            }

            cout << "> " << clean << ";\n";
            if (out.is_open())
                out << "> " << clean << ";\n";

            if (clean.find("CREATE FILE ") == 0)
            {
                string outName = clean.substr(12); // length of "CREATE FILE "
                out.open(outName);
                if (!out.is_open())
                {
                    cout << "Could not create " << outName << "\n";
                    return 1;
                }
            }
            else if (clean == "MARKBOOKS")
            {
                cout << filename << "\n";
                if (out.is_open())
                    out << filename << "\n";
            }

            stmt.clear();
        }
    }

    return 0;
}

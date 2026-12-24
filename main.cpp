#include <iostream>
#include <string>
#include <fstream>
#include <cctype>

using namespace std;

string trim(const string &s)
{
    size_t start = 0;
    while (start < s.size() && isspace(static_cast<unsigned char>(s[start])))
        start++;
    size_t end = s.size();
    while (end > start && isspace(static_cast<unsigned char>(s[end - 1])))
        end--;
    return s.substr(start, end - start);
}

int main()
{
    string filename = "fileInput.ms";
    ifstream in(filename);

    if (!in.is_open())
    {
        cout << "Could not open " << filename << endl;
        return 1;
    }

    ofstream out;
    string stmt;
    string line;

    while (getline(in, line))
    {
        stmt += line + " ";
        if (line.find(';') != string::npos)
        {
            string clean = trim(stmt);
            if (!clean.empty() && clean.back() == ';')
                clean.pop_back();
            clean = trim(clean);
            cout << ">" << clean << ";\n";
            if (out.is_open())
                out << "> " << clean << ";\n";
            if (clean.rfind("CREATE FILE ", 0) == 0)
            {
                string outName = trim(clean.substr(12));
                out.open(outName);
                if (!out.is_open())
                {
                    cout << "Could not create " << outName << endl;
                    return 1;
                }
            }
            else if (clean == "MARKBOOKS")
            {
                cout << filename << endl;
                if (out.is_open())
                    out << filename << endl;
            }
            stmt.clear();
        }
    }
    return 0;
}

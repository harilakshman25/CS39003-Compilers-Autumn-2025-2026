#include <bits/stdc++.h>
using namespace std;

void remove_whitespace(string &s) {
    s.erase(remove_if(s.begin(), s.end(), [](unsigned char ch) {
        return isspace(ch);
    }), s.end());
}

unordered_map<string, string> string_table;
                                           

bool is_valid_varname(const string &name) {
    if (name.empty() || !(isalpha(name[0]) || name[0] == '_')) return false;
    for (char c : name) {
        if (!(isalnum(c) || c == '_')) return false;
    }
    return true;
}

string process(string token) {
    string parsedtoken = "";
    int i2 = token.find('^');
    int pow = 1;
    if (i2 == -1) i2 = token.size();
    else pow = stoi(token.substr(i2 + 1));
    if (token[0] != '$') {
        parsedtoken = token.substr(0, i2);
    } else {
        parsedtoken = token.substr(1, i2 - 1);
        if (string_table.find(parsedtoken) == string_table.end()) {
            cout << "*** Undefined variable \"" << parsedtoken << "\"" << endl;
            parsedtoken = "";
        } else {
            parsedtoken = string_table[parsedtoken];
        }
    }
    string result = "";
    while (pow--) result += parsedtoken;
    return result;
}

string parse(string expr) {
    stringstream ss(expr);
    string token;
    string parsedstr = "";
    while (getline(ss, token, '.')) parsedstr += process(token);
    return parsedstr;
}

int main() {
    string s;
    while (getline(cin, s)) {
        remove_whitespace(s);
        if (s == "exit") return 0;
        int idx = s.find('=');
        if (idx == string::npos) {
            cout << "*** Invalid statement" << endl;
            continue;
        }

        string varname = s.substr(0, idx);
        if (!is_valid_varname(varname)) {
            cout << "*** Invalid variable name" << endl;
            continue;
        }

        string parsedstr = parse(s.substr(idx + 1));
        string_table[varname] = parsedstr;
        cout << varname << " is set to \"" << parsedstr << "\"" << endl;
        cout << endl;
    }
    return 0;
}

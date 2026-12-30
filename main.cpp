#include <iostream>
#include <string>
#include <sstream>
#include <vector>

using namespace std;

vector<string> parseArgs(const string& line) {
    vector<string> args;
    string current;
    bool inQuotes = false;
    for (char ch : line) {
        if (ch == '"' && !inQuotes) { inQuotes = true; }
        else if (ch == '"' && inQuotes) { inQuotes = false; }
        else if (ch == ' ' && !inQuotes) {
            if (!current.empty()) { args.push_back(current); current.clear(); }
        } else { current += ch; }
    }
    if (!current.empty()) args.push_back(current);
    return args;
}

string toUpper(string s) {
    for (auto& c : s) c = toupper(c);
    return s;
}

string encodeBulkString(const string& s) {
    return "$" + to_string(s.size()) + "\r\n" + s + "\r\n";
}

string ebnull(){
    return "$-1\r\n";
}

string es(const string &s){
    return "+" + s + "\r\n";
}

string ee(const string& s){
    return "-" + s + "\r\n";
}

string ei(int n){
    return ":" + to_string(n) + "\r\n";
}

string handleCommand(const vector<string>& args) {
    string cmd = toUpper(args[0]);
    int n = args.size();

    if (cmd == "PING") {
        
        if(n==1){
            return "+PONG\r\n";
        }
        if(n==2){
            return encodeBulkString(args[1]);
        }else{
            return ee("ERR wrong number of arguments for '"+args[0] +  "' command");
        }
    }
    if(cmd == "ECHO"){
        if(n==2){
            return encodeBulkString(args[1]);
        }else{
            return ee("ERR wrong number of arguments for '"+args[0] +  "' command");
        }
    }
    if(cmd == "COMMAND"){
        if(n == 2){
            if(toUpper(args[1]) == "DOCS"){
                return es("OK");
            }
        }else{
            return ee("ERR wrong number of arguments for '"+args[0] +  "' command");
        }
    }

    return ee("ERR unknown command '" + args[0] + "'");
}

int main() {
    string line;
    while (getline(cin, line)) {
        // trim trailing \r
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        auto args = parseArgs(line);
        cout << handleCommand(args);
        cout.flush();
    }
    return 0;
}

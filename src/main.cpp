#include <iostream>
#include "CampusCompass.h"

using namespace std;

int main() {
    CampusCompass compass;
    compass.ParseFiles();

    string n_lns_str;
    getline(cin, n_lns_str);
    int n_lns = stoi(n_lns_str);
    
    for (int i = 0; i < n_lns; i++) {
        string cmd;
        getline(cin, cmd);
        compass.parseCmd(cmd);
    }
    
    return 0;
}
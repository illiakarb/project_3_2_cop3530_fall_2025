#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <set>
#include <map>
#include <queue>
#include <functional>
#include <algorithm>
#include <sstream>
#include <iostream>
#include <fstream>
#include <climits>

using namespace std;

class CampusCompass {
private:    
    struct Student {
        string name;
        string id;
        int residenceLoc;
        vector<string> classes;
    };

    unordered_map<int, vector<vector<int>>> graph;    // location id: list of neigbors {location id, distance}
    unordered_map<int, string> locNames;              // location id: location name
    unordered_map<string, vector<string>> classCodes; // class code: {location id, start time, end time}
    unordered_map<string, Student> students;          // uf id: Student struct {name, uf id, residence location id, classes {class code}}
    set<vector<int>> closedEdges;                     // list of edges {start, end}
    
    bool isValidIdHelper(string& id);
    bool isValidNameHelper(string& name);
    bool isValidCodeHelper(string& code);
    int dijkstraHelper(int start, int end);
    bool isConnectedBFSHelper(int start, int end);
    int calcMSTHelper(set<int> vertices);
    vector<string> splitCmdHelper(string& cmd);
    int timeMinsHelper(string& time);

public:
    bool ParseFiles();
    bool parseCmd(string& cmd);
    bool insertStudent(vector<string>& args);
    bool removeStudent(vector<string>& args);
    bool dropClass(vector<string>& args);
    bool replaceClass(vector<string>& args);
    bool removeClass(vector<string>& args);
    bool toggleEdgesClosure(vector<string>& args);
    bool checkEdgeStatus(vector<string>& args);
    bool isConnected(vector<string>& args);
    bool printShortestEdges(vector<string>& args);
    bool printStudentZone(vector<string>& args);
};
#include "CampusCompass.h"

bool CampusCompass::ParseFiles() {
    string ln;
    
    ifstream edge_file("../data/edges.csv");
    if (!edge_file.is_open()) return false;
    
    getline(edge_file, ln);
    
    while (getline(edge_file, ln)) {
        stringstream ss(ln);
        string arg;
        vector<string> args;
        
        while (getline(ss, arg, ',')) {
            args.push_back(arg);
        }
        
        int loc1 = stoi(args[0]);
        int loc2 = stoi(args[1]);
        locNames[loc1] = args[2];
        locNames[loc2] = args[3];
        int time = stoi(args[4]);
        graph[loc1].push_back({loc2, time});
        graph[loc2].push_back({loc1, time});
    }
    edge_file.close();
    
    ifstream cls_file("../data/classes.csv");
    if (!cls_file.is_open()) return false;
    
    getline(cls_file, ln);
    
    while (getline(cls_file, ln)) {
        stringstream ss(ln);
        string arg;
        vector<string> args;
        
        while (getline(ss, arg, ',')) {
            args.push_back(arg);
        }
        
        string code = args[0];
        int locID = stoi(args[1]);
        string startTime = args[2];
        string endTime = args[3];
        classCodes[code] = {to_string(locID), startTime, endTime};
    }
    cls_file.close();
    
    return true;
}

bool CampusCompass::parseCmd(string& cmd) {
    vector<string> args = splitCmdHelper(cmd);
    if (args.empty()) {
        return false;
    } else if (args[0] == "insert" && args.size() >= 5) {
        return insertStudent(args);
    } else if (args[0] == "remove" && args.size() == 2) {
        return removeStudent(args);
    } else if (args[0] == "dropClass" && args.size() == 3) {
        return dropClass(args);
    } else if (args[0] == "replaceClass" && args.size() == 4) {
        return replaceClass(args);
    } else if (args[0] == "removeClass" && args.size() == 2) {
        return removeClass(args);
    } else if (args[0] == "toggleEdgesClosure" && args.size() >= 3) {
        return toggleEdgesClosure(args);
    } else if (args[0] == "checkEdgeStatus" && args.size() == 3) {
        return checkEdgeStatus(args);
    } else if (args[0] == "isConnected" && args.size() == 3) {
        return isConnected(args);
    } else if (args[0] == "printShortestEdges" && args.size() == 2) {
        return printShortestEdges(args);
    } else if (args[0] == "printStudentZone" && args.size() == 2) {
        return printStudentZone(args);
    }
    
    cout << "unsuccessful" << endl;
    return false;
}

bool CampusCompass::isValidIdHelper(string& id) {
    if (id.size() != 8) return false;
    for (char c : id) {
        if (!isdigit(c)) return false;
    }
    return students.count(id) == 0;
}

bool CampusCompass::isValidNameHelper(string& name) {
    for (char c : name) {
        if (!isalpha(c) && c != ' ') return false;
    }
    return true;
}

bool CampusCompass::isValidCodeHelper(string& code) {
    if (code.size() != 7) return false;
    for (int i = 0; i < 3; i++) {
        if (!isupper(code[i])) return false;
    }
    for (int i = 3; i < 7; i++) {
        if (!isdigit(code[i])) return false;
    }
    return classCodes.count(code) > 0;
}

vector<string> CampusCompass::splitCmdHelper(string& cmd) {
    vector<string> args;
    stringstream ss(cmd);
    string arg;
    
    while (ss >> arg) {
        if (arg.front() == '"') {
            string name = arg.substr(1);
            while (ss >> arg && arg.back() != '"') {
                name += " " + arg;
            }
            if (arg.back() == '"') {
                name += " " + arg.substr(0, arg.size() - 1);
            }
            args.push_back(name);
        } else {
            args.push_back(arg);
        }
    }
    
    return args;
}

int CampusCompass::timeMinsHelper(string& time) {
    size_t colonPos = time.find(':');
    if (colonPos == string::npos) return 0;
    return stoi(time.substr(0, colonPos)) * 60 + stoi(time.substr(colonPos + 1));
}

int CampusCompass::dijkstraHelper(int start, int end) {
    if (start == end) return 0;
    
    unordered_map<int, int> dist;
    priority_queue<vector<int>, vector<vector<int>>, greater<vector<int>>> minHeap;
    
    for (auto& node : graph) {
        dist[node.first] = INT_MAX;
    }
    
    dist[start] = 0;
    minHeap.push({0, start});
    
    while (!minHeap.empty()) {
        int currDist = minHeap.top()[0];
        int node = minHeap.top()[1];
        minHeap.pop();
        
        if (currDist > dist[node]) {
            continue;
        } else if (node == end) {
            return currDist;
        }
        
        for (auto& edge : graph[node]) {
            if (closedEdges.count({node, edge[0]}) > 0) continue;
            
            int newDist = currDist + edge[1];
            if (newDist < dist[edge[0]]) {
                dist[edge[0]] = newDist;
                minHeap.push({newDist, edge[0]});
            }
        }
    }
    
    return -1;
}

bool CampusCompass::isConnectedBFSHelper(int start, int end) {
    if (start == end) return true;
    
    set<int> visitedLocs;
    queue<int> toVisit;
    toVisit.push(start);
    visitedLocs.insert(start);
    
    while (!toVisit.empty()) {
        int curr = toVisit.front();
        toVisit.pop();
        
        for (vector<int> edge : graph[curr]) {
            if (closedEdges.count({curr, edge[0]}) > 0) {
                continue;
            } else if (edge[0] == end) {
                return true;
            } else if (visitedLocs.count(edge[0]) == 0) {
                visitedLocs.insert(edge[0]);
                toVisit.push(edge[0]);
            }
        }
    }
    
    return false;
}

int CampusCompass::calcMSTHelper(set<int> vertices) {
    if (vertices.size() == 0) return 0;
    
    set<int> visitedLocs;
    priority_queue<vector<int>, vector<vector<int>>, greater<vector<int>>> minHeap;
    minHeap.push({0, *vertices.begin(), -1});
    
    int totalCost = 0;
    size_t visitedCt = 0;
    size_t verticesSize = vertices.size();
    
    while (!minHeap.empty() && visitedCt < verticesSize) {
        vector<int> curr = minHeap.top();
        int weight = curr[0];
        int node = curr[1];
        minHeap.pop();
        
        if (visitedLocs.count(node) > 0) continue;
        
        visitedCt++;
        totalCost += weight;
        visitedLocs.insert(node);
        
        for (vector<int> edge : graph[node]) {
            if (vertices.count(edge[0]) == 0 || closedEdges.count({node, edge[0]}) > 0 || visitedLocs.count(edge[0]) > 0) {
                continue;
            }
            
            minHeap.push({edge[1], edge[0], node});
        }
    }
    
    return totalCost;
}

bool CampusCompass::insertStudent(vector<string>& args) {
    string name = args[1];
    string id = args[2];
    int residenceLoc = stoi(args[3]);
    int numClasses = stoi(args[4]);
    size_t expectedSize = 5 + static_cast<size_t>(numClasses);
    
    if (!isValidNameHelper(name) || !isValidIdHelper(id) || args.size() != expectedSize) {
        cout << "unsuccessful" << endl;
        return false;
    }
    
    Student student;
    student.name = name;
    student.id = id;
    student.residenceLoc = residenceLoc;
    
    for (int i = 0; i < numClasses; i++) {
        if (!isValidCodeHelper(args[5 + i])) {
            cout << "unsuccessful" << endl;
            return false;
        }
        student.classes.push_back(args[5 + i]);
    }
    
    students[id] = student;
    cout << "successful" << endl;
    return true;
}

bool CampusCompass::removeStudent(vector<string>& args) {
    string id = args[1];
    
    if (students.count(id) == 0) {
        cout << "unsuccessful" << endl;
        return false;
    } else {
        students.erase(id);
        cout << "successful" << endl;
        return true;
    }
}

bool CampusCompass::dropClass(vector<string>& args) {
    string id = args[1];
    string code = args[2];
    
    if (students.count(id) == 0 || classCodes.count(code) == 0) {
        cout << "unsuccessful" << endl;
        return false;
    }
    
    Student& student = students[id];
    
    for (size_t i = 0; i < student.classes.size(); i++) {
        if (student.classes[i] == code) {
            student.classes.erase(student.classes.begin() + i);

            if (student.classes.empty()) {
                students.erase(id);
            }
            
            cout << "successful" << endl;
            return true;
        }
    }
    
    cout << "unsuccessful" << endl;
    return false;
}

bool CampusCompass::replaceClass(vector<string>& args) {
    string id = args[1];
    string code1 = args[2];
    string code2 = args[3];
    
    if (students.count(id) == 0 || 
        classCodes.count(code1) == 0 ||
        classCodes.count(code2) == 0) {
        cout << "unsuccessful" << endl;
        return false;
    }
    
    Student& student = students[id];
    int code1Index = -1;
    bool code1Found = false;
    bool code2Found = false;
    
    for (size_t i = 0; i < student.classes.size(); i++) {
        if (student.classes[i] == code1) {
            code1Found = true;
            code1Index = static_cast<int>(i);
        } else if (student.classes[i] == code2) {
            code2Found = true;
            break;
        }
    }
    
    if (code2Found) {
        cout << "unsuccessful" << endl;
        return false; 
    }
    
    if (!code1Found) {
        cout << "unsuccessful" << endl;
        return false;
    }
    
    student.classes[static_cast<size_t>(code1Index)] = code2;
    cout << "successful" << endl;
    return true;
}

bool CampusCompass::removeClass(vector<string>& args) {
    string code = args[1];
    
    if (classCodes.count(code) == 0) {
        cout << "0" << endl;
        return true;
    }
    
    int count = 0;
    vector<string> emptyStudents;
    
    for (auto& [id, student] : students) {
        vector<string> tempClasses;
        
        for (string c : student.classes) {
            if (c != code) {
                tempClasses.push_back(c);
            }
        }
        
        if (tempClasses.size() < student.classes.size()) {
            student.classes = tempClasses;
            count++;
        }
        if (student.classes.empty()) {
            emptyStudents.push_back(id);
        }
    }
    
    for (string id : emptyStudents) {
        students.erase(id);
    }
    
    cout << count << endl;
    return true;
}

bool CampusCompass::toggleEdgesClosure(vector<string>& args) {
    int n = stoi(args[1]);
    
    for (int i = 0; i < n; i++) {
        int loc1 = stoi(args[2 + i * 2]);
        int loc2 = stoi(args[3 + i * 2]);
        
        vector<int> edge1 = {loc1, loc2};
        vector<int> edge2 = {loc2, loc1};
        
        if (closedEdges.count(edge1) > 0) {
            closedEdges.erase(edge1);
            closedEdges.erase(edge2);
        } else {
            closedEdges.insert(edge1);
            closedEdges.insert(edge2);
        }
    }
    
    cout << "successful" << endl;
    return true;
}

bool CampusCompass::checkEdgeStatus(vector<string>& args) {
    int loc1 = stoi(args[1]);
    int loc2 = stoi(args[2]);
    
    for (vector<int> edge : graph[loc1]) {
        if (edge[0] == loc2) {
            vector<int> existentEdge = {loc1, loc2};
            if (closedEdges.count(existentEdge) > 0) {
                cout << "closed" << endl;
            } else {
                cout << "open" << endl;
            }
            return true;
        }
    }
    
    cout << "DNE" << endl;
    return true;
}

bool CampusCompass::isConnected(vector<string>& args) {
    int loc1 = stoi(args[1]);
    int loc2 = stoi(args[2]);

    if (isConnectedBFSHelper(loc1, loc2)) {
        cout << "successful" << endl;
    } else {
        cout << "unsuccessful" << endl;
    }
    
    return true;
}

bool CampusCompass::printShortestEdges(vector<string>& args) {
    string id = args[1];
    
    if (students.count(id) == 0) {
        return false;
    }
    
    Student& student = students[id];
    map<string, string> shortestEdges;
    
    for (string code : student.classes) {
        int classLoc = stoi(classCodes[code][0]);
        int shortestEdge = dijkstraHelper(student.residenceLoc, classLoc);
        shortestEdges[code] = to_string(shortestEdge);
    }
    
    cout << "Name: " << student.name << endl;
    for (auto& [code, time] : shortestEdges) {
        cout << code << " | Total Time: " << time << endl;
    }
    
    return true;
}

bool CampusCompass::printStudentZone(vector<string>& args) {
    string id = args[1];
    
    if (students.count(id) == 0) {
        return false;
    }
    
    Student& student = students[id];
    set<int> vertices;
    vertices.insert(student.residenceLoc);
    
    for (string code : student.classes) {
        vertices.insert(stoi(classCodes[code][0]));
    }
    
    cout << "Student Zone Cost For " << student.name << ": " << calcMSTHelper(vertices) << endl;
    return true;
}
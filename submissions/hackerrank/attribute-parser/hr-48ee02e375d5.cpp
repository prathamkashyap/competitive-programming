#include <iostream>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <string>
#include <limits>
using namespace std;

class HRML_Tag {
public:
    void SetTagAttrInfo(const string& line);
    void PrintValue(const string& query) const;

private:
    vector<string> tagStack;                     // Stack to manage nested tags
    unordered_map<string, string> attrMap;       // Map to store attribute paths
};

void HRML_Tag::SetTagAttrInfo(const string& line) {
    if (line[1] == '/') {
        tagStack.pop_back();
        return;
    }

    stringstream ss(line);
    string tag, attr, eq, val;

    // Extract the tag name
    ss >> tag;
    tag = tag.substr(1);  
    if (tag.back() == '>') tag.pop_back();  
    tagStack.push_back(tag);

    // Build the full tag path
    string fullPath = "";
    for (const string& t : tagStack) {
        fullPath += (fullPath.empty() ? "" : ".") + t;
    }

    // Parse attributes
    while (ss >> attr >> eq) {
        getline(ss, val, '"');  // Read until first quote
        getline(ss, val, '"');  // Extract the actual value between quotes

        attrMap[fullPath + "~" + attr] = val;
    }
}

void HRML_Tag::PrintValue(const string& query) const {
    if (attrMap.find(query) != attrMap.end()) {
        cout << attrMap.at(query) << endl;
    } else {
        cout << "Not Found!" << endl;
    }
}

int main() {
    int N, Q;
    cin >> N >> Q;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    HRML_Tag hrml;

    // Read HRML lines
    for (int i = 0; i < N; ++i) {
        string line;
        getline(cin, line);
        hrml.SetTagAttrInfo(line);
    }

    // Read and execute queries
    for (int i = 0; i < Q; ++i) {
        string query;
        getline(cin, query);
        hrml.PrintValue(query);
    }

    return 0;
}

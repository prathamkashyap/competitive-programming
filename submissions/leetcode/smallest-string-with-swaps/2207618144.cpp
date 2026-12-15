#include <vector>
#include <string>
#include <queue>
#include <unordered_map>
#include <numeric>

using namespace std;

class Solution {
    vector<int> parent;

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    void unite(int a, int b) {
        int ra = find(a);
        int rb = find(b);
        if (ra != rb) {
            parent[rb] = ra;
        }
    }

public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);

        for (const auto& p : pairs) {
            unite(p[0], p[1]);
        }

        // Min-heap for each connected component
        unordered_map<int, priority_queue<char, vector<char>, greater<char>>> heaps;
        for (int i = 0; i < n; ++i) {
            heaps[find(i)].push(s[i]);
        }

        string ans;
        ans.reserve(n);
        for (int i = 0; i < n; ++i) {
            int root = find(i);
            ans.push_back(heaps[root].top());
            heaps[root].pop();
        }

        return ans;
    }
};
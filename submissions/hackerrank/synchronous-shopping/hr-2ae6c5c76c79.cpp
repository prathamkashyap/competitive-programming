#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'shop' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER k
 *  3. STRING_ARRAY centers
 *  4. 2D_INTEGER_ARRAY roads
 */

#include <bits/stdc++.h>
using namespace std;

struct State {
    long long dist;
    int node, mask;

    bool operator>(const State& other) const {
        return dist > other.dist;
    }
};

int shop(int n, int k, vector<string> centers, vector<vector<int>> roads) {
    vector<int> fish(n, 0);

    for (int i = 0; i < n; i++) {
        stringstream ss(centers[i]);
        int t;
        ss >> t;

        while (t--) {
            int x;
            ss >> x;
            fish[i] |= (1 << (x - 1));
        }
    }

    vector<vector<pair<int, int>>> adj(n);

    for (auto& road : roads) {
        int u = road[0] - 1;
        int v = road[1] - 1;
        int w = road[2];

        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    int totalMasks = 1 << k;
    int fullMask = totalMasks - 1;

    const long long INF = LLONG_MAX / 4;

    vector<vector<long long>> dist(
        n, vector<long long>(totalMasks, INF)
    );

    priority_queue<State, vector<State>, greater<State>> pq;

    dist[0][fish[0]] = 0;
    pq.push({0, 0, fish[0]});

    while (!pq.empty()) {
        auto [d, u, mask] = pq.top();
        pq.pop();

        if (d != dist[u][mask]) continue;

        for (auto [v, w] : adj[u]) {
            int newMask = mask | fish[v];
            long long newDist = d + w;

            if (newDist < dist[v][newMask]) {
                dist[v][newMask] = newDist;
                pq.push({newDist, v, newMask});
            }
        }
    }

    long long ans = INF;

    for (int i = 0; i < totalMasks; i++) {
        for (int j = i; j < totalMasks; j++) {
            if ((i | j) == fullMask) {
                ans = min(ans, max(dist[n - 1][i], dist[n - 1][j]));
            }
        }
    }

    return static_cast<int>(ans);
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

    int k = stoi(first_multiple_input[2]);

    vector<string> centers(n);

    for (int i = 0; i < n; i++) {
        string centers_item;
        getline(cin, centers_item);

        centers[i] = centers_item;
    }

    vector<vector<int>> roads(m);

    for (int i = 0; i < m; i++) {
        roads[i].resize(3);

        string roads_row_temp_temp;
        getline(cin, roads_row_temp_temp);

        vector<string> roads_row_temp = split(rtrim(roads_row_temp_temp));

        for (int j = 0; j < 3; j++) {
            int roads_row_item = stoi(roads_row_temp[j]);

            roads[i][j] = roads_row_item;
        }
    }

    int res = shop(n, k, centers, roads);

    fout << res << "\n";

    fout.close();

    return 0;
}

string ltrim(const string &str) {
    string s(str);

    s.erase(
        s.begin(),
        find_if(s.begin(), s.end(), not1(ptr_fun<int, int>(isspace)))
    );

    return s;
}

string rtrim(const string &str) {
    string s(str);

    s.erase(
        find_if(s.rbegin(), s.rend(), not1(ptr_fun<int, int>(isspace))).base(),
        s.end()
    );

    return s;
}

vector<string> split(const string &str) {
    vector<string> tokens;

    string::size_type start = 0;
    string::size_type end = 0;

    while ((end = str.find(" ", start)) != string::npos) {
        tokens.push_back(str.substr(start, end - start));

        start = end + 1;
    }

    tokens.push_back(str.substr(start));

    return tokens;
}

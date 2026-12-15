#include <bits/stdc++.h>

using namespace std;

vector<string> split_string(string);


vector<int> rustMurderer(int n, vector<vector<int>> roads) {
    // The final one-element row contains the source vertex S.
    int source = roads.back()[0];
    roads.pop_back();

    // Build adjacency lists for the given main roads.
    vector<vector<int>> adj(n + 1);

    for (const auto& road : roads) {
        int u = road[0];
        int v = road[1];

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> dist(n + 1, -1);
    vector<int> marked(n + 1, 0);

    queue<int> q;
    list<int> unvisited;

    dist[source] = 0;
    q.push(source);

    // Keep all vertices except the source in an ordered list.
    for (int i = 1; i <= n; ++i) {
        if (i != source) {
            unvisited.push_back(i);
        }
    }

    int stamp = 0;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        ++stamp;

        // Mark all main-road neighbours of u.
        for (int v : adj[u]) {
            marked[v] = stamp;
        }

        // Every unmarked unvisited vertex is reachable from u
        // through a village road.
        auto it = unvisited.begin();

        while (it != unvisited.end()) {
            int v = *it;

            if (marked[v] != stamp) {
                dist[v] = dist[u] + 1;
                q.push(v);

                it = unvisited.erase(it);
            } else {
                ++it;
            }
        }
    }

    // Return distances in ascending vertex-number order,
    // excluding the source vertex.
    vector<int> result;
    result.reserve(n - 1);

    for (int i = 1; i <= n; ++i) {
        if (i != source) {
            result.push_back(dist[i]);
        }
    }

    return result;
}


int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    int t;
    cin >> t;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int t_itr = 0; t_itr < t; t_itr++) {
        string nm_temp;
        getline(cin, nm_temp);

        vector<string> nm = split_string(nm_temp);

        int n = stoi(nm[0]);

        int m = stoi(nm[1]);

        vector<vector<int>> roads(m);
        for (int roads_row_itr = 0; roads_row_itr < m; roads_row_itr++) {
            roads[roads_row_itr].resize(2);

            for (int roads_column_itr = 0; roads_column_itr < 2; roads_column_itr++) {
                cin >> roads[roads_row_itr][roads_column_itr];
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        int s;
        cin >> s;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        roads.push_back({s});
        vector<int> result = rustMurderer(n, roads);

        for (int result_itr = 0; result_itr < result.size(); result_itr++) {
            fout << result[result_itr];

            if (result_itr != result.size() - 1) {
                fout << " ";
            }
        }

        fout << "\n";
    }

    fout.close();

    return 0;
}

vector<string> split_string(string input_string) {
    string::iterator new_end = unique(input_string.begin(), input_string.end(), [] (const char &x, const char &y) {
        return x == y and x == ' ';
    });

    input_string.erase(new_end, input_string.end());

    while (input_string[input_string.length() - 1] == ' ') {
        input_string.pop_back();
    }

    vector<string> splits;
    char delimiter = ' ';

    size_t i = 0;
    size_t pos = input_string.find(delimiter);

    while (pos != string::npos) {
        splits.push_back(input_string.substr(i, pos - i));

        i = pos + 1;
        pos = input_string.find(delimiter, i);
    }

    splits.push_back(input_string.substr(i, min(pos, input_string.length()) - i + 1));

    return splits;
}

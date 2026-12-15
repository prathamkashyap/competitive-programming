#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'roadsInHackerland' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. 2D_INTEGER_ARRAY roads
 */


struct DSU {
    vector<int> parent, sz;

    DSU(int n) {
        parent.resize(n);
        sz.assign(n, 1);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b) {
            return false;
        }

        if (sz[a] < sz[b]) {
            swap(a, b);
        }

        parent[b] = a;
        sz[a] += sz[b];

        return true;
    }
};

string roadsInHackerland(int n, vector<vector<int>> roads) {
    // Sort by exponent of the power-of-two road length.
    sort(roads.begin(), roads.end(),
         [](const vector<int>& a, const vector<int>& b) {
             return a[2] < b[2];
         });

    DSU dsu(n);

    // Each tree edge stores {neighbor, exponent}.
    vector<vector<pair<int, int>>> tree(n);
    int maxExponent = 0;
    int edgesUsed = 0;

    // Kruskal's algorithm.
    for (const auto& road : roads) {
        int u = road[0] - 1;
        int v = road[1] - 1;
        int c = road[2];

        maxExponent = max(maxExponent, c);

        if (dsu.unite(u, v)) {
            tree[u].push_back({v, c});
            tree[v].push_back({u, c});

            edgesUsed++;

            if (edgesUsed == n - 1) {
                break;
            }
        }
    }

    // Build a traversal order iteratively to avoid recursion depth issues.
    vector<int> parent(n, -2);
    vector<int> parentExponent(n, -1);
    vector<int> order;

    order.reserve(n);
    order.push_back(0);
    parent[0] = -1;

    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];

        for (const auto& edge : tree[u]) {
            int v = edge.first;
            int c = edge.second;

            if (parent[v] != -2) {
                continue;
            }

            parent[v] = u;
            parentExponent[v] = c;
            order.push_back(v);
        }
    }

    // coeff[c] is the total number of shortest-path contributions
    // associated with road length 2^c.
    vector<long long> coeff(maxExponent + 65, 0);
    vector<long long> subtree(n, 1);

    // Process children before parents.
    for (int i = (int)order.size() - 1; i > 0; i--) {
        int u = order[i];
        long long s = subtree[u];

        int c = parentExponent[u];

        coeff[c] += s * (n - s);
        subtree[parent[u]] += s;
    }

    // Normalize the coefficients into binary.
    for (int i = 0; i + 1 < (int)coeff.size(); i++) {
        coeff[i + 1] += coeff[i] / 2;
        coeff[i] %= 2;
    }

    // Convert the normalized bits to a binary string.
    int highest = (int)coeff.size() - 1;

    while (highest > 0 && coeff[highest] == 0) {
        highest--;
    }

    string answer;
    answer.reserve(highest + 1);

    for (int i = highest; i >= 0; i--) {
        answer.push_back(char('0' + coeff[i]));
    }

    return answer;
}


int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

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

    string result = roadsInHackerland(n, roads);

    fout << result << "\n";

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

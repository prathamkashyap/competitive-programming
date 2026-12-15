#include <iostream>
#include <vector>
#include <array>
#include <string>
#include <map>
#include <algorithm>

using namespace std;

const long long MOD = 1000000007LL;

struct NFAState {
    vector<int> eps;
    array<vector<int>, 2> go;
};

struct Fragment {
    int start, finish;
};

class RegexParser {
    const string& s;
    size_t pos = 0;
    vector<NFAState>& nfa;

    int newState() {
        nfa.emplace_back();
        return (int)nfa.size() - 1;
    }

public:
    RegexParser(const string& regex, vector<NFAState>& states)
        : s(regex), nfa(states) {}

    Fragment parse() {
        char c = s[pos];

        if (c == 'a' || c == 'b') {
            ++pos;

            int st = newState();
            int en = newState();

            nfa[st].go[c - 'a'].push_back(en);

            return {st, en};
        }

        ++pos; // Opening parenthesis
        Fragment left = parse();

        // Kleene star: (R*)
        if (s[pos] == '*') {
            ++pos;
            ++pos; // Closing parenthesis

            int st = newState();
            int en = newState();

            nfa[st].eps.push_back(left.start);
            nfa[st].eps.push_back(en);

            nfa[left.finish].eps.push_back(left.start);
            nfa[left.finish].eps.push_back(en);

            return {st, en};
        }

        // Union: (R1|R2)
        if (s[pos] == '|') {
            ++pos;
            Fragment right = parse();
            ++pos; // Closing parenthesis

            int st = newState();
            int en = newState();

            nfa[st].eps.push_back(left.start);
            nfa[st].eps.push_back(right.start);

            nfa[left.finish].eps.push_back(en);
            nfa[right.finish].eps.push_back(en);

            return {st, en};
        }

        // Concatenation: (R1R2)
        Fragment right = parse();
        ++pos; // Closing parenthesis

        nfa[left.finish].eps.push_back(right.start);

        return {left.start, right.finish};
    }
};

vector<int> epsilonClosure(
    const vector<int>& seeds,
    const vector<NFAState>& nfa
) {
    vector<char> visited(nfa.size(), false);
    vector<int> st;

    for (int v : seeds) {
        if (!visited[v]) {
            visited[v] = true;
            st.push_back(v);
        }
    }

    for (size_t i = 0; i < st.size(); ++i) {
        int v = st[i];

        for (int to : nfa[v].eps) {
            if (!visited[to]) {
                visited[to] = true;
                st.push_back(to);
            }
        }
    }

    sort(st.begin(), st.end());
    return st;
}

struct DFA {
    vector<array<int, 2>> go;
    vector<char> accept;
};

DFA determinize(const vector<NFAState>& nfa, Fragment f) {
    DFA dfa;
    vector<vector<int>> subsets;
    map<vector<int>, int> id;

    vector<int> initial = epsilonClosure({f.start}, nfa);

    subsets.push_back(initial);
    id[initial] = 0;

    dfa.go.push_back({-1, -1});
    dfa.accept.push_back(
        binary_search(initial.begin(), initial.end(), f.finish)
    );

    for (size_t head = 0; head < subsets.size(); ++head) {
        vector<int> current = subsets[head];

        for (int ch = 0; ch < 2; ++ch) {
            vector<int> destinations;

            for (int state : current) {
                for (int to : nfa[state].go[ch]) {
                    destinations.push_back(to);
                }
            }

            vector<int> next = epsilonClosure(destinations, nfa);

            auto it = id.find(next);
            int nextId;

            if (it == id.end()) {
                nextId = (int)subsets.size();

                id[next] = nextId;
                subsets.push_back(next);

                dfa.go.push_back({-1, -1});
                dfa.accept.push_back(
                    binary_search(
                        next.begin(), next.end(), f.finish
                    )
                );
            } else {
                nextId = it->second;
            }

            dfa.go[head][ch] = nextId;
        }
    }

    return dfa;
}

using Matrix = vector<vector<long long>>;

Matrix multiply(const Matrix& a, const Matrix& b) {
    int n = (int)a.size();

    Matrix c(n, vector<long long>(n, 0));

    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < n; ++k) {
            if (a[i][k] == 0) {
                continue;
            }

            long long x = a[i][k];

            for (int j = 0; j < n; ++j) {
                if (b[k][j] == 0) {
                    continue;
                }

                c[i][j] =
                    (c[i][j] + x * b[k][j]) % MOD;
            }
        }
    }

    return c;
}

Matrix matrixPower(Matrix base, long long exp) {
    int n = (int)base.size();

    Matrix result(n, vector<long long>(n, 0));

    for (int i = 0; i < n; ++i) {
        result[i][i] = 1;
    }

    while (exp > 0) {
        if (exp & 1LL) {
            result = multiply(result, base);
        }

        exp >>= 1LL;

        if (exp > 0) {
            base = multiply(base, base);
        }
    }

    return result;
}

int countStrings(string r, int l) {
    vector<NFAState> nfa;

    RegexParser parser(r, nfa);
    Fragment fragment = parser.parse();

    DFA dfa = determinize(nfa, fragment);

    int n = (int)dfa.go.size();

    // Adjacency matrix of the DFA.
    Matrix adjacency(n, vector<long long>(n, 0));

    for (int u = 0; u < n; ++u) {
        for (int ch = 0; ch < 2; ++ch) {
            int v = dfa.go[u][ch];
            adjacency[u][v] =
                (adjacency[u][v] + 1) % MOD;
        }
    }

    // adjacency^l counts paths of exactly l characters.
    Matrix ways = matrixPower(adjacency, l);

    long long answer = 0;

    for (int v = 0; v < n; ++v) {
        if (dfa.accept[v]) {
            answer = (answer + ways[0][v]) % MOD;
        }
    }

    return (int)answer;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        string r;
        int l;

        cin >> r >> l;

        cout << countStrings(r, l) << '\n';
    }

    return 0;
}

#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'airports' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. INTEGER d
 *  2. INTEGER_ARRAY x
 */

struct Node {
    int mn, mx, maxGap;

    Node() : mn(0), mx(0), maxGap(-1) {}
    Node(int a, int b, int c) : mn(a), mx(b), maxGap(c) {}
};

Node mergeNodes(const Node& a, const Node& b) {
    if (a.maxGap == -1) return b;
    if (b.maxGap == -1) return a;

    return Node(a.mn, b.mx,
                max({a.maxGap, b.maxGap, b.mn - a.mx}));
}

class SegmentTree {
    int size;
    vector<Node> tree;
    unordered_map<int, int> index;

public:
    SegmentTree(const vector<int>& values) {
        int n = values.size();

        for (int i = 0; i < n; i++)
            index[values[i]] = i;

        size = 1;
        while (size < n) size <<= 1;

        tree.resize(2 * size);
    }

    void add(int x) {
        int p = size + index[x];
        tree[p] = Node(x, x, 0);

        while (p > 1) {
            p >>= 1;
            tree[p] = mergeNodes(tree[p << 1],
                                 tree[p << 1 | 1]);
        }
    }

    Node query(int l, int r) {
        if (l > r) return Node();

        Node leftResult, rightResult;

        l += size;
        r += size;

        while (l <= r) {
            if (l & 1)
                leftResult = mergeNodes(leftResult, tree[l++]);

            if (!(r & 1))
                rightResult = mergeNodes(tree[r--], rightResult);

            l >>= 1;
            r >>= 1;
        }

        return mergeNodes(leftResult, rightResult);
    }
};

    vector<int> airports(int d, vector<int> x) {
        int n = x.size();
        vector<int> ans(n, 0);

        if (n <= 1 || d == 0)
            return ans;

        vector<int> values = x;
        sort(values.begin(), values.end());
        values.erase(unique(values.begin(), values.end()),
                     values.end());

        SegmentTree seg(values);

        int left = 0, right = (int)values.size() - 1;

        int mn = min(x[0], x[1]);
        int mx = max(x[0], x[1]);

        ans[1] = max(0, d - (mx - mn));

        for (int i = 2; i < n; i++) {
            int cur = x[i];

            if (cur < mn) {
                seg.add(mn);
                mn = cur;
            } else if (cur > mx) {
                seg.add(mx);
                mx = cur;
            } else {
                seg.add(cur);
            }

            while (left < (int)values.size() &&
                   mx - values[left] >= d)
                left++;

            while (right >= 0 &&
                   values[right] - mn >= d)
                right--;

            int L = mx - d;
            int R = mn + d;

            if (L >= R || left > right) {
                ans[i] = 0;
                continue;
            }

            Node res = seg.query(left, right);

            if (res.maxGap == -1) {
                ans[i] = 0;
            } else {
                int largestGap = max({
                    res.maxGap,
                    res.mn - L,
                    R - res.mx
                });

                ans[i] = R - L - largestGap;
            }
        }

        return ans;
    }


int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string q_temp;
    getline(cin, q_temp);

    int q = stoi(ltrim(rtrim(q_temp)));

    for (int q_itr = 0; q_itr < q; q_itr++) {
        string first_multiple_input_temp;
        getline(cin, first_multiple_input_temp);

        vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

        int n = stoi(first_multiple_input[0]);

        int d = stoi(first_multiple_input[1]);

        string x_temp_temp;
        getline(cin, x_temp_temp);

        vector<string> x_temp = split(rtrim(x_temp_temp));

        vector<int> x(n);

        for (int i = 0; i < n; i++) {
            int x_item = stoi(x_temp[i]);

            x[i] = x_item;
        }

        vector<int> result = airports(d, x);

        for (size_t i = 0; i < result.size(); i++) {
            fout << result[i];

            if (i != result.size() - 1) {
                fout << " ";
            }
        }

        fout << "\n";
    }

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

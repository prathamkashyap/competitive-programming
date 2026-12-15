#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

class SegmentTree {
private:
    struct Node {
        long long sum = 0;
        long long mn = 0;
        long long mx = 0;
        long long lazy = 0;
    };

    int n;
    vector<Node> tree;

    long long floorDiv(long long x, long long d) {
        if (x >= 0)
            return x / d;

        return -((-x + d - 1) / d);
    }

    void pull(int node) {
        tree[node].sum =
            tree[node * 2].sum +
            tree[node * 2 + 1].sum;

        tree[node].mn =
            min(tree[node * 2].mn,
                tree[node * 2 + 1].mn);

        tree[node].mx =
            max(tree[node * 2].mx,
                tree[node * 2 + 1].mx);
    }

    void applyAdd(int node, int l, int r, long long x) {
        tree[node].sum += x * (r - l + 1LL);
        tree[node].mn += x;
        tree[node].mx += x;
        tree[node].lazy += x;
    }

    void push(int node, int l, int r) {
        if (tree[node].lazy == 0 || l == r)
            return;

        int mid = (l + r) / 2;

        applyAdd(node * 2, l, mid, tree[node].lazy);
        applyAdd(node * 2 + 1, mid + 1, r, tree[node].lazy);

        tree[node].lazy = 0;
    }

    void build(int node, int l, int r,
               const vector<int>& a) {
        if (l == r) {
            tree[node].sum = a[l];
            tree[node].mn = a[l];
            tree[node].mx = a[l];
            return;
        }

        int mid = (l + r) / 2;

        build(node * 2, l, mid, a);
        build(node * 2 + 1, mid + 1, r, a);

        pull(node);
    }

    void rangeAdd(int node, int l, int r,
                  int ql, int qr, long long x) {
        if (qr < l || r < ql)
            return;

        if (ql <= l && r <= qr) {
            applyAdd(node, l, r, x);
            return;
        }

        push(node, l, r);

        int mid = (l + r) / 2;

        rangeAdd(node * 2, l, mid, ql, qr, x);
        rangeAdd(node * 2 + 1, mid + 1, r, ql, qr, x);

        pull(node);
    }

    void rangeDivide(int node, int l, int r,
                     int ql, int qr, long long d) {
        if (qr < l || r < ql)
            return;

        if (ql <= l && r <= qr) {
            long long newMin = floorDiv(tree[node].mn, d);
            long long newMax = floorDiv(tree[node].mx, d);

            /*
                If all values in this segment change by the
                same amount, floor division is equivalent to
                adding one constant to the whole segment.
            */
            if (newMax - newMin == tree[node].mx - tree[node].mn) {
                applyAdd(
                    node,
                    l,
                    r,
                    newMin - tree[node].mn
                );
                return;
            }
        }

        if (l == r) {
            long long newValue = floorDiv(tree[node].mn, d);

            applyAdd(
                node,
                l,
                r,
                newValue - tree[node].mn
            );

            return;
        }

        push(node, l, r);

        int mid = (l + r) / 2;

        rangeDivide(node * 2, l, mid, ql, qr, d);
        rangeDivide(node * 2 + 1, mid + 1, r, ql, qr, d);

        pull(node);
    }

    long long querySum(int node, int l, int r,
                       int ql, int qr) {
        if (qr < l || r < ql)
            return 0;

        if (ql <= l && r <= qr)
            return tree[node].sum;

        push(node, l, r);

        int mid = (l + r) / 2;

        return querySum(node * 2, l, mid, ql, qr) +
               querySum(node * 2 + 1, mid + 1, r, ql, qr);
    }

    long long queryMin(int node, int l, int r,
                       int ql, int qr) {
        if (qr < l || r < ql)
            return LLONG_MAX;

        if (ql <= l && r <= qr)
            return tree[node].mn;

        push(node, l, r);

        int mid = (l + r) / 2;

        return min(
            queryMin(node * 2, l, mid, ql, qr),
            queryMin(node * 2 + 1, mid + 1, r, ql, qr)
        );
    }

public:
    SegmentTree(const vector<int>& a) {
        n = (int)a.size();
        tree.resize(4 * n + 5);
        build(1, 0, n - 1, a);
    }

    void add(int l, int r, long long x) {
        rangeAdd(1, 0, n - 1, l, r, x);
    }

    void divide(int l, int r, long long d) {
        rangeDivide(1, 0, n - 1, l, r, d);
    }

    long long getSum(int l, int r) {
        return querySum(1, 0, n - 1, l, r);
    }

    long long getMin(int l, int r) {
        return queryMin(1, 0, n - 1, l, r);
    }
};

int main()
{
    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input =
        split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);
    int q = stoi(first_multiple_input[1]);

    string box_temp_temp;
    getline(cin, box_temp_temp);

    vector<string> box_temp =
        split(rtrim(box_temp_temp));

    vector<int> box(n);

    for (int i = 0; i < n; i++) {
        int box_item = stoi(box_temp[i]);
        box[i] = box_item;
    }

    SegmentTree st(box);

    while (q--) {
        string query_temp;
        getline(cin, query_temp);

        vector<string> query = split(rtrim(query_temp));

        int type = stoi(query[0]);
        int l = stoi(query[1]);
        int r = stoi(query[2]);

        if (type == 1) {
            long long c = stoll(query[3]);
            st.add(l, r, c);
        }
        else if (type == 2) {
            long long d = stoll(query[3]);
            st.divide(l, r, d);
        }
        else if (type == 3) {
            cout << st.getMin(l, r) << '\n';
        }
        else {
            cout << st.getSum(l, r) << '\n';
        }
    }

    return 0;
}

string ltrim(const string &str) {
    string s(str);

    s.erase(
        s.begin(),
        find_if(
            s.begin(),
            s.end(),
            not1(ptr_fun<int, int>(isspace))
        )
    );

    return s;
}

string rtrim(const string &str) {
    string s(str);

    s.erase(
        find_if(
            s.rbegin(),
            s.rend(),
            not1(ptr_fun<int, int>(isspace))
        ).base(),
        s.end()
    );

    return s;
}

vector<string> split(const string &str) {
    vector<string> tokens;

    string::size_type start = 0;
    string::size_type end = 0;

    while ((end = str.find(" ", start)) != string::npos) {
        tokens.push_back(
            str.substr(start, end - start)
        );

        start = end + 1;
    }

    tokens.push_back(str.substr(start));

    return tokens;
}

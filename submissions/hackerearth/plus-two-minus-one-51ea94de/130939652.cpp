#include<bits/stdc++.h>
using namespace std;
using ll = long long;

ll solve(int n, vector<int> a) {
    ll sum = 0, req = 0;

    for (int x : a) {
        sum += x;

        if (x < 0)
            req += (-x + 1) / 2;
    }

    if (sum > 0)
        return -1;

    ll ans = -sum;

    return req <= ans ? ans : -1;
}

int main() {

    ios::sync_with_stdio(0);
    cin.tie(0);
    int T;
    cin >> T;
    for(int t_i = 0; t_i < T; t_i++)
    {
        int N;
        cin >> N;
        vector<int> A(N);
        for(int i_A = 0; i_A < N; i_A++)
        {
        	cin >> A[i_A];
        }

        long long out_;
        out_ = solve(N, A);
        cout << out_;
        cout << "\n";
    }
}
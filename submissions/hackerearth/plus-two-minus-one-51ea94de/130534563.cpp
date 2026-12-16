#include<bits/stdc++.h>
using namespace std;
using ll = long long;
ll solve (int N, vector<int> A) {
   /*
   N: Represents the size of the array A
   A: Represents the elements of
   array A
   */

    ll sum = 0, need = 0;

    for (int x : A) {
        sum += x;
        if (x > 0)
            need += (-x + 1LL) / 2;;
    }

    if (sum > 0)
        return -1;

    ll ops = -sum;

    if (need > ops) return -1;

    return ops;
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
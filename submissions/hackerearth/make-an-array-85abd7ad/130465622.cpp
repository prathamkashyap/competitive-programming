// #include<bits/stdc++.h>
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
using ll = long long;

ll solve (int N, vector<int> A) {
   ll sum = 0;
   ll mx = 0;
   
   for (int x : A) {
    sum += x;
    mx = max(mx, ll(x));
   }

   if (N == 1) {
    return (A[0] == 0) ? 0 : -1;
   }

   if (sum % (N - 1) != 0)
    return -1;

   ll ans = sum / (N - 1);

   if (mx > ans)
    return -1;

   return ans;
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

        int out_;
        out_ = solve(N, A);
        cout << out_;
        cout << "\n";
    }
}
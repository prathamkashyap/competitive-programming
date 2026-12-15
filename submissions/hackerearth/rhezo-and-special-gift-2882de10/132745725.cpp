#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;
const ull MOD = 1000000007ULL;
int D;

typedef vector<vector<ull>> Mat;

Mat mul(const Mat& A, const Mat& B) {
    Mat C(D, vector<ull>(D, 0));
    for (int i = 0; i < D; i++)
        for (int k = 0; k < D; k++) {
            if (!A[i][k]) continue;
            for (int j = 0; j < D; j++)
                C[i][j] = (C[i][j] + A[i][k] * B[k][j]) % MOD;
        }
    return C;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long N;
    int M;
    cin >> N >> M;
    vector<int> cnt(101, 0);
    D = 1;
    for (int i = 0; i < M; i++) {
        int a;
        cin >> a;
        cnt[a]++;
        D = max(D, a);
    }

    // State vector: [f(n), f(n-1), ..., f(n-D+1)]
    Mat T(D, vector<ull>(D, 0));
    for (int j = 0; j < D; j++) T[0][j] = cnt[j + 1];
    for (int i = 1; i < D; i++) T[i][i - 1] = 1;

    Mat R(D, vector<ull>(D, 0));
    for (int i = 0; i < D; i++) R[i][i] = 1;

    while (N > 0) {
        if (N & 1) R = mul(R, T);
        T = mul(T, T);
        N >>= 1;
    }
    // v_0 = [1, 0, ..., 0], so f(N) = R[0][0]
    cout << R[0][0] % MOD << "\n";
    return 0;
}
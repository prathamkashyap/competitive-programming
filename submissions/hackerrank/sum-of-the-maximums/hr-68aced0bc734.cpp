#include <algorithm>
#include <cassert>
#include <cstdio>
#include <vector>

using namespace std;

using LL = long long;

const int N = 135010;
const int SQRT = 400;

LL A[N], dp[N], dp2[N], PS[N], ans[N], dp3[N];
int st[N], top, arr[N], len, st2[N], top2;

vector<int> B[N];

struct Query {
    int l, r;
} Q[N];

bool cmp(int i, int j) {
    return Q[i].r < Q[j].r;
}

LL get2(int ll, int rr, int n, int L, int len) {
    LL ret = 0;
    assert(len > 0);
    LL mx = -(LL)1000000000;

    for (int i = rr; i >= ll; i--) {
        mx = max(mx, A[i]);

        if (mx >= A[arr[len]]) {
            ret += mx * (n + 1 - L);
            continue;
        }

        int l = 1, h = len, p = 0;

        while (l <= h) {
            int m = (l + h) / 2;

            if (A[arr[m]] >= mx) {
                p = m;
                h = m - 1;
            } else {
                l = m + 1;
            }
        }

        ret += mx * (arr[p] - L);
        ret += PS[len] - PS[p - 1];
    }

    return ret;
}

LL get(int l, int r) {
    LL ret = 0;
    top2 = 0;

    int R = l;

    while (R <= r) {
        while (top2 && A[st2[top2]] <= A[R])
            top2--;

        int lpos = top2 ? st2[top2] : l - 1;

        dp3[R] = (R - lpos) * A[R]
               + (top2 ? dp3[lpos] : 0);

        st2[++top2] = R;
        ret += dp3[R];
        R++;
    }

    return ret;
}

int main() {
    int n, q;

    if (scanf("%d%d", &n, &q) != 2)
        return 0;

    for (int i = 1; i <= n; i++)
        scanf("%lld", &A[i]);

    for (int i = 1; i <= q; i++) {
        scanf("%d%d", &Q[i].l, &Q[i].r);
        B[Q[i].l / SQRT].push_back(i);
    }

    for (int i = 0; i <= n / SQRT; i++) {
        sort(B[i].begin(), B[i].end(), cmp);

        int L = (i + 1) * SQRT;
        int R = L;

        top = len = 0;
        LL add = 0;

        for (int j = 0; j < (int)B[i].size(); j++) {
            int idx = B[i][j];
            int l = Q[idx].l;
            int r = Q[idx].r;

            ans[idx] = get(l, min(r, L - 1));

            if (r < L)
                continue;

            while (R <= r) {
                while (top && A[st[top]] <= A[R])
                    top--;

                int lpos = top ? st[top] : L - 1;

                dp2[R] = (R - lpos) * A[R]
                       + (top ? dp2[lpos] : 0);

                st[++top] = R;

                if (!len || A[R] > A[arr[len]]) {
                    if (len) {
                        dp[arr[len]] =
                            (R - arr[len]) * A[arr[len]];

                        PS[len] = PS[len - 1] + dp[arr[len]];
                    }

                    arr[++len] = R;
                    dp[R] = (r - R + 1) * A[R];
                    PS[len] = PS[len - 1] + dp[R];
                }

                add += dp2[R];
                R++;
            }

            dp[arr[len]] = (r - arr[len] + 1) * A[arr[len]];
            PS[len] = PS[len - 1] + dp[arr[len]];

            ans[idx] += add;
            ans[idx] += get2(l, L - 1, r, L, len);
        }
    }

    for (int i = 1; i <= q; i++)
        printf("%lld\n", ans[i]);

    return 0;
}

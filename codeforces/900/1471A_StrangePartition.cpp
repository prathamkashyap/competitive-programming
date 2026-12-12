#include <iostream>
using namespace std;

void solve() {
  int n;
  long long x;
  cin >> n >> x;

  long long total_sum = 0;
  long long max_beauty = 0;

  for (int i=0; i<n; i++) {
    long long val;
    cin >> val;
    total_sum += val;
    max_beauty += (val + x - 1)/x;
  }

  long long min_beauty = (total_sum + x - 1) / x;
  cout << min_beauty << ' ' << max_beauty << '\n';
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  if (cin >> t) {
    while (t--) {
      solve();
    }
  }

  return 0;
}
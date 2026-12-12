#include <iostream>
#include <string>

using namespace std;

void solve() {
  string s;
  cin >> s;

  if (s.front() != s.back()) {
    s.back() = s.front();
  }

  cout << s << '\n';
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
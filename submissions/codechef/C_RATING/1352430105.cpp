    #include <bits/stdc++.h>
    #define ll long long int
    #define ld long double
    using namespace std;
     
    void mainSolve()
    {
      int x, y;
      cin >> x >> y;
      int diff = y - x;
      int ans = diff / 8 + (diff % 8 != 0);
      cout << ans << endl;
    }
     
    int main()
    {
    #ifndef ONLINE_JUDGE
      freopen("input.txt", "r", stdin);
      freopen("output.txt", "w", stdout);
    #endif
      int t;
      cin >> t;
      while (t--)
      {
        mainSolve();
      }
      return 0;
    }
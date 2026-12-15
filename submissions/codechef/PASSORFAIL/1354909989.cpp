#include <bits/stdc++.h>
using namespace std;

int main()
{
     int tests;
     cin >> tests;
     while (tests--)
     {
          int n, x, p;
          cin >> n >> x >> p;

          if (3 * x - (n - x) >= p)
               cout << "PASS" << endl;
          else
               cout << "FAIL" << endl;
     }
}

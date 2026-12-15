#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    string fractionToDecimal(int numerator, int denominator) {
        if (numerator == 0) return "0";
        string res;
        if ((numerator < 0) ^ (denominator < 0)) res.push_back('-');
        long long num = llabs((long long)numerator);
        long long den = llabs((long long)denominator);
        long long integer = num / den;
        res += to_string(integer);
        long long rem = num % den;
        if (rem == 0) return res;
        res.push_back('.');
        unordered_map<long long, int> pos;
        while (rem != 0) {
            if (pos.count(rem)) {
                int idx = pos[rem];
                res.insert(idx, "(");
                res.push_back(')');
                break;
            }
            pos[rem] = (int)res.size();
            rem *= 10;
            long long digit = rem / den;
            res.push_back(char('0' + digit));
            rem %= den;
        }
        return res;
    }
};

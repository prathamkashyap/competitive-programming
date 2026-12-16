#include<bits/stdc++.h>
using namespace std;

long long solve(int n, vector<int> nums) {
    unordered_map<int, long long> freq;
    long long ans = 0;

    for (int x : nums) {
        int sum = 0;
        int t = x;

        while (t) {
            sum += t % 10;
            t /= 10;
        }

        ans += freq[sum];
        freq[sum]++;
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;

    vector<int> nums(n);
    for (int i = 0; i < n; i++)
        cin >> nums[i];

    long long out_ = solve(n, nums);
    cout << out_;

    return 0;
}
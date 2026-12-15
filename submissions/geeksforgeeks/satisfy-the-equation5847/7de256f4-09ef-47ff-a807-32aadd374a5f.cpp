class Solution {
public:
    vector<int> findPairs(vector<int>& arr) {
        int n = arr.size();

        unordered_map<int, int> freq, pairCount;

        for (int x : arr) {
            freq[x]++;
        }

        for (int a = 0; a < n; a++) {
            for (int b = a + 1; b < n; b++) {
                pairCount[arr[a] + arr[b]]++;
            }
        }

        for (int a = 0; a < n; a++) {
            for (int b = a + 1; b < n; b++) {
                int sum = arr[a] + arr[b];

                int countA = freq[arr[b]];
                int countB = freq[arr[a]];

                if (arr[a] == arr[b]) {
                    countA--;
                    countB--;
                }

                int valid = pairCount[sum] - countA - countB + 1;

                if (valid <= 0) {
                    continue;
                }

                for (int c = a + 1; c < n; c++) {
                    if (c == b) continue;

                    for (int d = c + 1; d < n; d++) {
                        if (d == b) continue;

                        if (arr[c] + arr[d] == sum) {
                            return {a, b, c, d};
                        }
                    }
                }
            }
        }

        return {-1, -1, -1, -1};
    }
};
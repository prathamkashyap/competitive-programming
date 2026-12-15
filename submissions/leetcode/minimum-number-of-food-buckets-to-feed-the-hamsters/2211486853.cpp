#include <string>
using namespace std;

class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size();
        int buckets = 0;

        for (int i = 0; i < n; ++i) {
            if (hamsters[i] == 'H') {
                // 1. Check if already fed by a bucket on the left
                if (i > 0 && hamsters[i - 1] == 'B') {
                    continue;
                }
                
                // 2. Greedily place a bucket on the right to potentially feed i + 2
                if (i + 1 < n && hamsters[i + 1] == '.') {
                    hamsters[i + 1] = 'B';
                    ++buckets;
                }
                // 3. Otherwise, place a bucket on the left
                else if (i > 0 && hamsters[i - 1] == '.') {
                    hamsters[i - 1] = 'B';
                    ++buckets;
                }
                // 4. Trapped hamster
                else {
                    return -1;
                }
            }
        }

        return buckets;
    }
};

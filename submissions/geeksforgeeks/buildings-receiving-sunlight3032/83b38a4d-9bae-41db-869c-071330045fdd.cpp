#include <climits>
#include <vector>

using namespace std;

class Solution {
  public:
    int visibleBuildings(vector<int>& arr) {
        int max_height = INT_MIN;
        int visible = 0;

        for (int h : arr) {
            if (h >= max_height) {
                ++visible;
                max_height = h;
            }
        }

        return visible;
    }
};

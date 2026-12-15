#include <cstdlib>
#include <vector>

using namespace std;

class Solution {
  public:
    vector<int> reducePairs(vector<int>& arr) {
        vector<int> st;
        st.reserve(arr.size());

        for (int x : arr) {
            bool destroyed = false;

            while (!st.empty() && ((st.back() > 0 && x < 0) || (st.back() < 0 && x > 0))) {
                long long top_abs = llabs(static_cast<long long>(st.back()));
                long long cur_abs = llabs(static_cast<long long>(x));

                if (top_abs < cur_abs) {
                    st.pop_back();
                } else if (top_abs == cur_abs) {
                    st.pop_back();
                    destroyed = true;
                    break;
                } else {
                    destroyed = true;
                    break;
                }
            }

            if (!destroyed) {
                st.push_back(x);
            }
        }

        return st;
    }
};

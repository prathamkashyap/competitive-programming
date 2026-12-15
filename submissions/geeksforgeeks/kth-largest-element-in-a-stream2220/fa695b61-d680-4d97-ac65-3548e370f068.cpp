class Solution {
public:
    vector<int> kthLargest(vector<int>& arr, int k) {
        priority_queue<int, vector<int>, greater<int>> pq;
        vector<int> ans;
        ans.reserve(arr.size());

        for (int x : arr) {
            pq.push(x);

            if (pq.size() > k) {
                pq.pop();
            }

            if (pq.size() < k) {
                ans.push_back(-1);
            } else {
                ans.push_back(pq.top());
            }
        }

        return ans;
    }
};
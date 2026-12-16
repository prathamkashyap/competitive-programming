/**
 * @file monotonic_stack_queue.cpp
 * @brief Monotonic Stack (Next Greater/Smaller, Histogram) & Monotonic Deque (Sliding Window Min/Max)
 */

#include <algorithm>
#include <deque>
#include <stack>
#include <vector>

// Returns index of the first strictly greater element to the right, or -1 if none.
inline std::vector<int> next_greater_indices(const std::vector<long long>& a) {
    int n = static_cast<int>(a.size());
    std::vector<int> res(n, -1);
    std::stack<int> st;
    for (int i = 0; i < n; ++i) {
        while (!st.empty() && a[st.top()] < a[i]) {
            res[st.top()] = i;
            st.pop();
        }
        st.push(i);
    }
    return res;
}

// Returns index of the first strictly smaller element to the right, or -1 if none.
inline std::vector<int> next_smaller_indices(const std::vector<long long>& a) {
    int n = static_cast<int>(a.size());
    std::vector<int> res(n, -1);
    std::stack<int> st;
    for (int i = 0; i < n; ++i) {
        while (!st.empty() && a[st.top()] > a[i]) {
            res[st.top()] = i;
            st.pop();
        }
        st.push(i);
    }
    return res;
}

// Computes the largest rectangular area in a histogram in O(N) time.
inline long long largest_rectangle_histogram(const std::vector<long long>& heights) {
    int n = static_cast<int>(heights.size());
    std::stack<int> st;
    long long best = 0;
    for (int i = 0; i <= n; ++i) {
        long long cur = (i == n) ? 0LL : heights[i];
        while (!st.empty() && heights[st.top()] >= cur) {
            long long h = heights[st.top()];
            st.pop();
            int left = st.empty() ? -1 : st.top();
            long long width = i - left - 1;
            best = std::max(best, h * width);
        }
        st.push(i);
    }
    return best;
}

// Returns the maximum of every contiguous window of size k in O(N) time.
inline std::vector<long long> sliding_window_max(const std::vector<long long>& a, int k) {
    int n = static_cast<int>(a.size());
    if (k <= 0 || k > n) return {};
    std::deque<int> dq;
    std::vector<long long> res;
    res.reserve(n - k + 1);
    for (int i = 0; i < n; ++i) {
        while (!dq.empty() && dq.front() <= i - k) dq.pop_front();
        while (!dq.empty() && a[dq.back()] <= a[i]) dq.pop_back();
        dq.push_back(i);
        if (i >= k - 1) res.push_back(a[dq.front()]);
    }
    return res;
}

// Returns the minimum of every contiguous window of size k in O(N) time.
inline std::vector<long long> sliding_window_min(const std::vector<long long>& a, int k) {
    int n = static_cast<int>(a.size());
    if (k <= 0 || k > n) return {};
    std::deque<int> dq;
    std::vector<long long> res;
    res.reserve(n - k + 1);
    for (int i = 0; i < n; ++i) {
        while (!dq.empty() && dq.front() <= i - k) dq.pop_front();
        while (!dq.empty() && a[dq.back()] >= a[i]) dq.pop_back();
        dq.push_back(i);
        if (i >= k - 1) res.push_back(a[dq.front()]);
    }
    return res;
}

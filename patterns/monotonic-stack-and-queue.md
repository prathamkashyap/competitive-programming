# Monotonic Stack & Monotonic Queue

## When to Recognize
- "Next greater element" or "next smaller element" to the left/right
- Span, visibility, or stock-span style queries
- Largest rectangle in a histogram or maximal rectangle in a binary matrix
- Sliding window maximum or minimum over fixed-size subarrays
- DP transitions that take the min/max over a bounded sliding range

## Core Idea & Invariant
- **Monotonic Stack**: Maintain indices in strictly increasing or decreasing value order. When a new element violates the monotonicity invariant, pop elements until restored—each popped element resolves its answer in $O(1)$ amortized time.
- **Monotonic Deque**: Maintain candidate indices for a sliding window in monotonic order:
  1. Evict expired indices from the front (`dq.front() <= i - k`).
  2. Pop dominated indices from the back before pushing `i`.
  3. The front of the deque is always the optimal candidate for the current window.

## Complexity
- **Time**: $O(N)$ amortized (every index is pushed once and popped at most once).
- **Space**: $O(N)$ for stack/deque and result array.

## Common Pitfalls
- Storing values instead of indices in the stack/deque (indices are needed for width calculations and window expiration).
- Forgetting the sentinel flush at `i == n` (`cur = 0`) in histogram area calculations.
- Using `<` vs `<=` inconsistently when handling duplicate values (can double-count subarrays if both left and right bounds are non-strict).

## Template
- [`templates/cpp/monotonic_stack_queue.cpp`](../templates/cpp/monotonic_stack_queue.cpp)

## Cross-Platform Solved Examples
- LeetCode — Next Greater Element I: [`submissions/leetcode/next-greater-element-i/1590737428.cpp`](../submissions/leetcode/next-greater-element-i/1590737428.cpp)
- LeetCode — Longest Valid Parentheses: [`submissions/leetcode/longest-valid-parentheses/1541594617.cpp`](../submissions/leetcode/longest-valid-parentheses/1541594617.cpp)
- HackerRank — Largest Rectangle: [`submissions/hackerrank/largest-rectangle/hr-ac675bb2df7d.cpp`](../submissions/hackerrank/largest-rectangle/hr-ac675bb2df7d.cpp)
- GeeksforGeeks — Largest Rectangle with Column Swaps: [`submissions/geeksforgeeks/find-the-largest-rectangle-of-1s-with-swapping-of-columns-allowed0243/25479fcf-cd57-4ca0-85d0-93106f76fab0.cpp`](../submissions/geeksforgeeks/find-the-largest-rectangle-of-1s-with-swapping-of-columns-allowed0243/25479fcf-cd57-4ca0-85d0-93106f76fab0.cpp)

---

[← Back to Patterns](README.md)

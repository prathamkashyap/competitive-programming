# Curated Interview Problems

A curated set of representative problems from this repository for interview preparation across Codeforces and the imported submission archive (`submissions/`).

This is a focused subset, not an exhaustive list. Quality over quantity.

## Arrays & Two Pointers

### Prefix Sums & Hashing
- [codeforces/1100/1832B_MaximumSum.cpp](../codeforces/1100/1832B_MaximumSum.cpp) - Prefix sums with sorting
- [codeforces/1100/313B_IlyaandQueries.cpp](../codeforces/1100/313B_IlyaandQueries.cpp) - Prefix sums on string
- [codeforces/1200/433B_KuriyamaMirai'sStones.cpp](../codeforces/1200/433B_KuriyamaMirai'sStones.cpp) - Prefix sums on original and sorted arrays
- [submissions/leetcode/two-sum/1422176175.cpp](../submissions/leetcode/two-sum/1422176175.cpp) - Two Sum (LeetCode)
- [submissions/leetcode/3sum/1528238999.cpp](../submissions/leetcode/3sum/1528238999.cpp) - 3Sum with sorted two pointers (LeetCode)

**Template**: [templates/cpp/prefix_sums.cpp](../templates/cpp/prefix_sums.cpp)

## Sliding Window & Monotonic Stack

- [submissions/leetcode/find-all-anagrams-in-a-string/1608783582.cpp](../submissions/leetcode/find-all-anagrams-in-a-string/1608783582.cpp) - Fixed-size character frequency window (LeetCode)
- [submissions/leetcode/next-greater-element-i/1590737428.cpp](../submissions/leetcode/next-greater-element-i/1590737428.cpp) - Monotonic stack next greater element (LeetCode)
- [submissions/hackerrank/largest-rectangle/hr-ac675bb2df7d.cpp](../submissions/hackerrank/largest-rectangle/hr-ac675bb2df7d.cpp) - Largest Rectangle in Histogram (HackerRank)
- [submissions/geeksforgeeks/find-the-largest-rectangle-of-1s-with-swapping-of-columns-allowed0243/25479fcf-cd57-4ca0-85d0-93106f76fab0.cpp](../submissions/geeksforgeeks/find-the-largest-rectangle-of-1s-with-swapping-of-columns-allowed0243/25479fcf-cd57-4ca0-85d0-93106f76fab0.cpp) - Largest Rectangle with Column Swaps (GeeksforGeeks)

**Templates**:
- [templates/cpp/sliding_window.cpp](../templates/cpp/sliding_window.cpp)
- [templates/cpp/monotonic_stack_queue.cpp](../templates/cpp/monotonic_stack_queue.cpp)

## Binary Search

### Standard & Binary Search on Answer
- [codeforces/1100/1850E_CardboardforPictures.cpp](../codeforces/1100/1850E_CardboardforPictures.cpp) - Binary search on width
- [codeforces/1100/1873E_BuildinganAquarium.cpp](../codeforces/1100/1873E_BuildinganAquarium.cpp) - Binary search on height
- [codeforces/1200/1613C_PoisonedDagger.cpp](../codeforces/1200/1613C_PoisonedDagger.cpp) - Binary search on k
- [submissions/leetcode/median-of-two-sorted-arrays/1709688339.java](../submissions/leetcode/median-of-two-sorted-arrays/1709688339.java) - Median of Two Sorted Arrays (LeetCode)

**Pattern**: [patterns/binary-search.md](../patterns/binary-search.md)

## Graphs & Trees

### BFS, DFS & Topological Sort
- [submissions/leetcode/number-of-islands/2097461758.cpp](../submissions/leetcode/number-of-islands/2097461758.cpp) - Grid connected components (LeetCode)
- [submissions/leetcode/course-schedule/2066831616.cpp](../submissions/leetcode/course-schedule/2066831616.cpp) - Cycle detection / topological sort (LeetCode)
- [submissions/geeksforgeeks/detect-cycle-in-a-directed-graph/06c1bae6-e5d4-4261-9040-754672cd4c48.cpp](../submissions/geeksforgeeks/detect-cycle-in-a-directed-graph/06c1bae6-e5d4-4261-9040-754672cd4c48.cpp) - Directed Graph Cycle (GeeksforGeeks)

### Shortest Paths & MST
- [submissions/hackerrank/floyd-city-of-blinding-lights/hr-6f83a418c3b5.cpp](../submissions/hackerrank/floyd-city-of-blinding-lights/hr-6f83a418c3b5.cpp) - All-pairs shortest paths (HackerRank)
- [submissions/hackerrank/prim-s-mst-special-subtree/hr-17ec9ce080d2.cpp](../submissions/hackerrank/prim-s-mst-special-subtree/hr-17ec9ce080d2.cpp) - Prim's Minimum Spanning Tree (HackerRank)
- [submissions/leetcode/find-critical-and-pseudo-critical-edges-in-minimum-spanning-tree/1481636631.cpp](../submissions/leetcode/find-critical-and-pseudo-critical-edges-in-minimum-spanning-tree/1481636631.cpp) - Kruskal + DSU MST edge classification (LeetCode)

### Trees
- [submissions/leetcode/binary-tree-maximum-path-sum/1481638886.cpp](../submissions/leetcode/binary-tree-maximum-path-sum/1481638886.cpp) - Binary Tree Maximum Path Sum (LeetCode)
- [submissions/geeksforgeeks/minimum-absolute-difference-in-bst-1665139652/0685c630-11f4-4fa0-b608-3ab377bf9d7d.cpp](../submissions/geeksforgeeks/minimum-absolute-difference-in-bst-1665139652/0685c630-11f4-4fa0-b608-3ab377bf9d7d.cpp) - BST inorder traversal property (GeeksforGeeks)

**Template**: [templates/cpp/graph_traversal.cpp](../templates/cpp/graph_traversal.cpp)

## Dynamic Programming & Backtracking

- [submissions/hackerrank/the-coin-change-problem/hr-408d665ff148.cpp](../submissions/hackerrank/the-coin-change-problem/hr-408d665ff148.cpp) - Unbounded knapsack / Coin Change (HackerRank)
- [submissions/hackerrank/the-longest-common-subsequence/hr-02bd60a7f203.cpp](../submissions/hackerrank/the-longest-common-subsequence/hr-02bd60a7f203.cpp) - Longest Common Subsequence (HackerRank)
- [submissions/geeksforgeeks/longest-increasing-path-in-a-matrix/cac78a2e-379d-4bb2-9165-2bf9e6f66030.cpp](../submissions/geeksforgeeks/longest-increasing-path-in-a-matrix/cac78a2e-379d-4bb2-9165-2bf9e6f66030.cpp) - Memoized Grid DAG DP (GeeksforGeeks)
- [submissions/leetcode/combination-sum/1531219628.cpp](../submissions/leetcode/combination-sum/1531219628.cpp) - Combination Sum backtracking (LeetCode)
- [submissions/hackerearth/n-queensrecursion-tutorial/131829316.cpp](../submissions/hackerearth/n-queensrecursion-tutorial/131829316.cpp) - N-Queens backtracking (HackerEarth)

**Pattern**: [patterns/dynamic-programming.md](../patterns/dynamic-programming.md)

## Bit Manipulation & XOR Trie

- [submissions/hackerrank/xor-key/hr-0c25ded899ba.cpp](../submissions/hackerrank/xor-key/hr-0c25ded899ba.cpp) - Persistent / Bitwise XOR queries (HackerRank)
- [submissions/hackerearth/xor-pairs-4-ae23b208/131217515.cpp](../submissions/hackerearth/xor-pairs-4-ae23b208/131217515.cpp) - XOR Pairs (HackerEarth)
- [submissions/geeksforgeeks/find-xor-of-numbers-from-l-to-r/81badee6-0f8f-4677-8456-fb8d26f1d974.cpp](../submissions/geeksforgeeks/find-xor-of-numbers-from-l-to-r/81badee6-0f8f-4677-8456-fb8d26f1d974.cpp) - Range XOR prefix identity (GeeksforGeeks)

**Template**: [templates/cpp/bit_trie.cpp](../templates/cpp/bit_trie.cpp)

## Greedy & Data Structures

- [submissions/leetcode/merge-intervals/1769583056.cpp](../submissions/leetcode/merge-intervals/1769583056.cpp) - Merge Intervals (LeetCode)
- [submissions/leetcode/jump-game-ii/2065640470.cpp](../submissions/leetcode/jump-game-ii/2065640470.cpp) - Greedy BFS reachability (LeetCode)

**Templates**:
- [templates/cpp/dsu.cpp](../templates/cpp/dsu.cpp)
- [templates/cpp/segment_tree.cpp](../templates/cpp/segment_tree.cpp)
- [templates/cpp/fenwick_tree.cpp](../templates/cpp/fenwick_tree.cpp)
- [templates/cpp/modular_arithmetic.cpp](../templates/cpp/modular_arithmetic.cpp)
- [templates/cpp/sieve_prime.cpp](../templates/cpp/sieve_prime.cpp)

## Practice Strategy

1. **Start with templates**: Understand reusable components
2. **Practice by difficulty**: 800 → 900 → 1000 → 1100 → 1200 (plus LeetCode Medium/Hard & GFG)
3. **Focus on patterns**: Recognize problem shapes
4. **Review pitfalls**: Check [notes/pitfalls/](../notes/pitfalls/) for common mistakes

## Complete Index

For the complete curated problem index, see [docs/generated/problem-index.md](../docs/generated/problem-index.md).

## Further Reading

- [dsa-roadmap.md](dsa-roadmap.md) - Progressive learning path
- [patterns.md](patterns.md) - Quick recognition guide
- [../patterns/](../patterns/) - In-depth pattern documentation

"""
-------------------------------------------------------
Problem : 3841. Palindromic Path Queries in a Tree
Approach: Binary Lifting + Euler Tour + XOR Fenwick Tree
Pattern : Tree / LCA / Bit Manipulation / Range Updates

Preprocessing: O(n log n)
Each query  : O(log n)
Each update : O(log n)
Aux Space   : O(n log n)

Key Insight:
Changing a node's character XOR-updates the root
prefix masks of every node in its subtree.
Euler intervals and a Fenwick tree handle these
updates efficiently.
-------------------------------------------------------
"""

from typing import List


class Solution:
    def palindromePath(
        self,
        n: int,
        edges: List[List[int]],
        s: str,
        queries: List[str]
    ) -> List[bool]:
        adj = [[] for _ in range(n)]

        for u, v in edges:
            adj[u].append(v)
            adj[v].append(u)

        LOG = n.bit_length()

        parent = [0] * n
        depth = [0] * n
        tin = [0] * n
        tout = [0] * n
        prefix = [0] * n

        timer = 0
        stack = [(0, -1, 0)]

        while stack:
            u, p, exiting = stack.pop()

            if exiting:
                tout[u] = timer - 1
                continue

            parent[u] = u if p == -1 else p
            depth[u] = 0 if p == -1 else depth[p] + 1
            tin[u] = timer
            timer += 1

            own_mask = 1 << (ord(s[u]) - ord('a'))
            prefix[u] = (0 if p == -1 else prefix[p]) ^ own_mask

            stack.append((u, p, 1))

            for v in adj[u]:
                if v != p:
                    stack.append((v, u, 0))

        up = [[0] * n for _ in range(LOG)]
        up[0] = parent[:]

        for k in range(1, LOG):
            for u in range(n):
                up[k][u] = up[k - 1][up[k - 1][u]]

        bit = [0] * (n + 2)

        def add(index: int, value: int) -> None:
            i = index + 1

            while i < len(bit):
                bit[i] ^= value
                i += i & -i

        def point_query(index: int) -> int:
            result = 0
            i = index + 1

            while i > 0:
                result ^= bit[i]
                i -= i & -i

            return result

        def range_xor(left: int, right: int, value: int) -> None:
            if value == 0:
                return

            add(left, value)
            add(right + 1, value)

        def lca(u: int, v: int) -> int:
            if depth[u] < depth[v]:
                u, v = v, u

            diff = depth[u] - depth[v]
            k = 0

            while diff:
                if diff & 1:
                    u = up[k][u]

                diff >>= 1
                k += 1

            if u == v:
                return u

            for k in range(LOG - 1, -1, -1):
                if up[k][u] != up[k][v]:
                    u = up[k][u]
                    v = up[k][v]

            return up[0][u]

        chars = list(s)
        answer = []

        for query in queries:
            parts = query.split()
            operation = parts[0]
            u = int(parts[1])

            if operation == "update":
                c = parts[2]

                old_mask = 1 << (ord(chars[u]) - ord('a'))
                new_mask = 1 << (ord(c) - ord('a'))
                delta = old_mask ^ new_mask

                range_xor(tin[u], tout[u], delta)
                chars[u] = c

            else:
                v = int(parts[2])
                ancestor = lca(u, v)

                mask_u = prefix[u] ^ point_query(tin[u])
                mask_v = prefix[v] ^ point_query(tin[v])
                ancestor_mask = 1 << (
                    ord(chars[ancestor]) - ord('a')
                )

                path_mask = mask_u ^ mask_v ^ ancestor_mask

                answer.append(
                    (path_mask & (path_mask - 1)) == 0
                )

        return answer
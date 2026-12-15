class Solution:
    def maximumGain(self, s: str, x: int, y: int) -> int:
        def remove(s, a, b, val):
            stack = []
            ans = 0
            for ch in s:
                if stack and stack[-1] == a and ch == b:
                    stack.pop()
                    ans += val
                else:
                    stack.append(ch)
            return ''.join(stack), ans

        if x >= y:
            s, ans1 = remove(s, 'a', 'b', x)
            _, ans2 = remove(s, 'b', 'a', y)
        else:
            s, ans1 = remove(s, 'b', 'a', y)
            _, ans2 = remove(s, 'a', 'b', x)
        return ans1 + ans2

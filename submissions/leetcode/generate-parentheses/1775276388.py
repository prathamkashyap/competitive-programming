# Approach 1
# class Solution:
#     def generateParenthesis(self, n: int) -> List[str]:
#         stack = []
#         res = []
#         def backtrack(openN, closedN):
#             if (openN == closedN == n):
#                 res.append("".join(stack))
#                 return
#             if openN < n:
#                 stack.append("(")
#                 backtrack(openN+1, closedN)
#                 stack.pop()
#             if closedN < openN:
#                 stack.append(")")
#                 backtrack(openN, closedN+1)
#                 stack.pop()
#         backtrack(0,0)
#         return res

# Approach 2
class Solution:
    def generateParenthesis(self, n: int) -> List[str]:
        res = []
        def backtrack(open_n, closed_n, path):
            if open_n == closed_n == n:
                res.append(path)
                return
            if open_n < n:
                backtrack(open_n+1, closed_n, path + "(")
            if closed_n < open_n:
                backtrack(open_n, closed_n+1, path + ")")
        backtrack(0, 0, "")
        return res
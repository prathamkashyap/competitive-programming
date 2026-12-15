class Solution:
    def kthCharacter(self, k: int) -> str:
        s = "a"
        
        while len(s) < k:
            next_part = ""
            for c in s:
                next_part += chr(ord(c) + 1)
            s += next_part
        
        return s[k - 1]
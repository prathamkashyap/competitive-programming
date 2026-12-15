class Solution:
    def reverseBits(self, n: int) -> int:

        reversed_num = 0
        for i in range(32):
        # Extract the i-th bit from the original number (from right to left)
            bit = (n >> i) & 1
            # Place this bit at the (31-i)-th position in the reversed number (from left to right)
            reversed_num |= (bit << (31 - i))
        return reversed_num
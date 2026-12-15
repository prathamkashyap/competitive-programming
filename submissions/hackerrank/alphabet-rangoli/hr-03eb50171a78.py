"""def print_rangoli(size):
    k = size
    l=1
    for i in range(size):
        for _ in range(2*(k-1)):
            print("-", end="")
        for j in range(l):   
            print(chr(size+96), end="")
            if i == j:
                break
            print("-", end="")
            print(chr(size+95), end="")
        for _ in range(2*(k-1)):
            print("-", end="")
        k-=1
        l+=1
        print()
"""
def print_rangoli(size):
    row = size + (size-1)
    col = row + (row-1)
    n = (row/2)+0.5
    mul = 1
    # your code goes here
    for i in range(1, row+1):
        s = [chr(97+size-j) for j in range(1, mul+1)]
        r = list(reversed(s))
        s = s[:-1]+r
        s = '-'.join(s)
        if i >= n:
            mul -= 1
        else:
            mul += 1
        print(s.center(col, '-'))


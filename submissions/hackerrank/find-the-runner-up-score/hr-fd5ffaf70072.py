n = int(input())
arr = sorted(list(set(map(int, input().split()))))
print(arr[len(arr)-2])

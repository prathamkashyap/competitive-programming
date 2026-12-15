if __name__ == '__main__':
    x = int(input())
    y = int(input())
    z = int(input())
    n = int(input())
#     perm=[]
#     item = []
#     for i in range(x+1):
#         item.append(i)
#         for j in range(y+1):
#             item.append(j)
#             for k in range(z+1):
#                 item.append(k)
#                 perm.append(item)
#                 item.pop()
#             item.pop()    
#         item.pop()
#     for i in perm:
#         if sum(i) == n:
#             perm.remove(i) 
#     print(perm)       

perm = []
for i in range(x + 1):
    for j in range(y + 1):
        for k in range(z + 1):
            if i + j + k != n:
                perm.append([i, j, k])

print(perm)

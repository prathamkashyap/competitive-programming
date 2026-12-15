if __name__ == '__main__':
    st = input()
    l=len(st)
    aln=0
    alb=0
    di=0
    lo=0
    up=0
    
    for i in range(l):
        re=st[i].isalnum()
        if(re==True):
            aln+=1
        rea=st[i].isalpha()
        if(rea==True):
            alb+=1
        reb=st[i].isdigit()
        if(reb==True):
            di+=1
        rec=st[i].islower()
        if(rec==True):
            lo+=1
        red=st[i].isupper()
        if(red==True):
            up+=1
    if (aln>0):
        print("True")
    else:
        print("False")
    if (alb>0):
        print("True")
    else:
        print("False")
    if (di>0):
        print("True")
    else:
        print("False")
    if (lo>0):
        print("True")
    else:
        print("False")
    if (up>0):
        print("True")
    else:
        print("False")


# if __name__ == '__main__':
#     s = input()
#     for i in s:
#         if i.isalpha():
#             print(True)
#             break
#         if i == s[-1]:
#             print(False)
#     # print(True) if s.isalnum() else print(False)
#     for i in s:
#         if i.isalpha():
#             print(True)
#             break
#         if i == s[-1]:
#             print(False)
#     # print("True") if s.isalpha() else print("False")
#     for i in s:
#         if i.isdigit():
#             print(True)
#             break
#         if i == s[-1]:
#             print(False)
#     # print("True") if s.isdigit() else print("False")
#     for i in s:
#         if i.islower():
#             print(True)
#             break
#         if i == s[-1]:
#             print(False)
#     # print("True") if s.islower() else print("False")
#     for i in s:
#         if i.isupper():
#             print(True)
#             break
#         if i == s[-1]:
#             print(False)
#     # print("True") if s.isupper() else print("False")


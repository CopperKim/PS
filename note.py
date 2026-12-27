n = int(input())

for i in range(1, n+1) :
    for j in range(1, n+1) :
        l = min(i-1, n-i, j-1, n-j)
        k = n*n - (n-2*l) * (n-2*l)

        a = i - l 
        b = j - l 

        m = n - 2*l 

        if (a == 1) : 
            print(k + b, end = " ")
        elif (b == m) :
            print(k + m + a - 1, end = " ")
        elif (a == m) : 
            print(k + 3 * m - 1 - b, end = " ")
        else : 
            print(k + 4 * m - 2 - a, end = " ")

    print()
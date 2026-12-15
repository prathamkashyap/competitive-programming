import re

# Read matrix dimensions
first_multiple_input = input().rstrip().split()
n, m = int(first_multiple_input[0]), int(first_multiple_input[1])

# Read matrix
matrix = []
for _ in range(n):
    matrix_item = input()
    matrix.append(matrix_item)

# Decode matrix
decoded_script = ''.join([matrix[i][j] for j in range(m) for i in range(n)])

# Clean script using regex
cleaned_script = re.sub(r'(?<=\w)[^\w]+(?=\w)', ' ', decoded_script)

print(cleaned_script)

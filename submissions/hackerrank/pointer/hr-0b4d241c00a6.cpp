#include <cstdio>
#include <cstdlib>

void update(int *a, int *b) {
    // Store the original values
    int original_a = *a;
    int original_b = *b;
    
    // First, update a to contain the sum
    *a = original_a + original_b;
    
    // Then, update b to contain the absolute difference
    *b = abs(original_a - original_b);
}

int main() {
    int a, b;
    
    // Read input values
    scanf("%d %d", &a, &b);
    
    // Call update function with address of a and b
    update(&a, &b);
    
    // Print updated values
    printf("%d\n%d", a, b);
    
    return 0;
}

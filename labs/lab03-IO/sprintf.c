#include <stdio.h>
#define MAX 22

// Compile by: gcc -g -fsanitize=address sprintf.c 
// Try invalid age like 1234567890 (potentially cause stack overflow)

int main() {
    int n;
    printf("Enter your age: ");
    scanf("%d", &n);

    char str[MAX];
    sprintf(str, "You are %d years old", n);
    puts(str);

    return 0;
}
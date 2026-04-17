#include <stdio.h>
#include <stdlib.h>

#define MAX 1000

int isBalanced(char *expr) {
    char stack[MAX];
    int top = -1;
    
    for (int i = 0; expr[i] != '\0'; i++) {
        char ch = expr[i];
        
        // Push opening brackets/parentheses
        if (ch == '(' || ch == '[') {
            stack[++top] = ch;
        } 
        // Check closing brackets/parentheses
        else if (ch == ')' || ch == ']') {
            if (top == -1) return 0; // No matching opening
            
            char last = stack[top--]; // Pop from stack
            
            // Check if matching pair
            if ((ch == ')' && last != '(') || 
                (ch == ']' && last != '['))
                return 0; // Mismatched pair
        }
    }
    
    return top == -1; // Stack should be empty if balanced
}

int main() {
    FILE *file;
    char filename[100];
    char line[MAX];
    
    // Get filename from user
    printf("Enter the filename: ");
    scanf("%s", filename);
    
    // Open file for reading
    file = fopen(filename, "r");
    
    if (file == NULL) {
        printf("Error: Could not open file '%s'\n", filename);
        return 1;
    }
    
    printf("\nChecking brackets and parentheses in file: %s\n", filename);
    printf("=================================================\n\n");
    
    int lineNum = 1;
    int allBalanced = 1;
    
    // Read file line by line
    while (fgets(line, MAX, file) != NULL) {
        int result = isBalanced(line);
        
        printf("Line %d: %s", lineNum, line);
        printf("Result: %s\n\n", result ? "Balanced" : " Not Balanced");
        
        if (!result) allBalanced = 0;
        lineNum++;
    }
    
    printf("=================================================\n");
    printf("Overall: %s\n", allBalanced ? "All lines are balanced" : "Some lines have errors");
    
    fclose(file);
    return 0;
}

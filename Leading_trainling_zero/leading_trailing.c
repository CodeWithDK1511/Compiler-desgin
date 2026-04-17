#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_PRODUCTION_LENGTH 10
#define MAX_PRODUCTIONS 30
#define MAX_SYMBOLS 26 // Max number of non-terminals (A-Z)
#define MAX_TERMINALS 50 // Max number of terminals

// Structure to hold a single production rule (e.g., A -> Bc)
typedef struct production {
    char lhs;
    char rhs[MAX_PRODUCTION_LENGTH];
    int length_of_rhs;
} production;

// --- Global Variables ---
production production_list[MAX_PRODUCTIONS];
int N = 0; // Total number of productions

char non_terminals_used[MAX_SYMBOLS];
int number_of_non_terminals = 0;

char terminals_used[MAX_TERMINALS];
int number_of_terminals = 0;

// Arrays to store the calculated LEADING and TRAILING sets
char leading[MAX_SYMBOLS][MAX_TERMINALS];
char trailing[MAX_SYMBOLS][MAX_TERMINALS];


// --- Function Prototypes ---
void TakeInputOfProductions(production* prod);
bool IsNonTerminal(char test_character);
int FindNonTerminalIndex(char non_terminal);
void AddToSet(char* set, char symbol);

int main(void) {
    // --- Initialization ---
    for (int i = 0; i < MAX_SYMBOLS; i++) {
        leading[i][0] = '\0';
        trailing[i][0] = '\0';
    }

    // --- 1. Take Grammar Input ---
    printf("How many productions do you want to give: ");
    scanf("%d", &N);
    getchar(); // Consume the newline character left by scanf

    printf("\nEnter the productions (e.g., E->E+T or S->a):\n");
    for (int i = 0; i < N; i++) {
        TakeInputOfProductions(&production_list[i]);
    }

    // --- 2. Find all unique Non-Terminals ---
    for (int i = 0; i < N; i++) {
        bool already_exists = false;
        for (int j = 0; j < number_of_non_terminals; j++) {
            if (non_terminals_used[j] == production_list[i].lhs) {
                already_exists = true;
                break;
            }
        }
        if (!already_exists) {
            non_terminals_used[number_of_non_terminals++] = production_list[i].lhs;
        }
    }

    // --- 3. Find all unique Terminals ---
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < production_list[i].length_of_rhs; j++) {
            char currentChar = production_list[i].rhs[j];
            if (!IsNonTerminal(currentChar) && currentChar != '#') { // '#' represents epsilon
                bool already_exists = false;
                for (int k = 0; k < number_of_terminals; k++) {
                    if (terminals_used[k] == currentChar) {
                        already_exists = true;
                        break;
                    }
                }
                if (!already_exists) {
                    terminals_used[number_of_terminals++] = currentChar;
                }
            }
        }
    }


    // --- 4. Calculate LEADING Sets ---
    // First pass: Find terminals that are at the start or right after a non-terminal.
    for (int i = 0; i < N; i++) {
        int lhs_index = FindNonTerminalIndex(production_list[i].lhs);
        
        // Rule: A -> a... (where 'a' is a terminal)
        if (!IsNonTerminal(production_list[i].rhs[0])) {
            AddToSet(leading[lhs_index], production_list[i].rhs[0]);
        }
        // Rule: A -> B a... (where 'B' is NT, 'a' is terminal)
        else if (production_list[i].length_of_rhs > 1 && !IsNonTerminal(production_list[i].rhs[1])) {
            AddToSet(leading[lhs_index], production_list[i].rhs[1]);
        }
    }

    // Second pass: Iteratively compute closure. For rules like A -> B...
    bool changed;
    do {
        changed = false;
        for (int i = 0; i < N; i++) {
            int lhs_index = FindNonTerminalIndex(production_list[i].lhs);
            char first_rhs_char = production_list[i].rhs[0];

            if (IsNonTerminal(first_rhs_char)) {
                int rhs_index = FindNonTerminalIndex(first_rhs_char);
                int original_len = strlen(leading[lhs_index]);

                // Merge LEADING(B) into LEADING(A)
                for (int j = 0; j < strlen(leading[rhs_index]); j++) {
                    AddToSet(leading[lhs_index], leading[rhs_index][j]);
                }

                if (strlen(leading[lhs_index]) > original_len) {
                    changed = true;
                }
            }
        }
    } while (changed);


    // --- 5. Calculate TRAILING Sets ---
    // First pass: Find terminals that are at the end or left before a non-terminal.
    for (int i = 0; i < N; i++) {
        int lhs_index = FindNonTerminalIndex(production_list[i].lhs);
        int last_pos = production_list[i].length_of_rhs - 1;

        // Rule: A -> ...a (where 'a' is a terminal)
        if (!IsNonTerminal(production_list[i].rhs[last_pos])) {
            AddToSet(trailing[lhs_index], production_list[i].rhs[last_pos]);
        }
        // Rule: A -> ...a B (where 'B' is NT, 'a' is terminal)
        else if (production_list[i].length_of_rhs > 1 && !IsNonTerminal(production_list[i].rhs[last_pos - 1])) {
             AddToSet(trailing[lhs_index], production_list[i].rhs[last_pos - 1]);
        }
    }

    // Second pass: Iteratively compute closure. For rules like A -> ...B
    do {
        changed = false;
        for (int i = 0; i < N; i++) {
            int lhs_index = FindNonTerminalIndex(production_list[i].lhs);
            int last_pos = production_list[i].length_of_rhs - 1;
            char last_rhs_char = production_list[i].rhs[last_pos];

            if (IsNonTerminal(last_rhs_char)) {
                int rhs_index = FindNonTerminalIndex(last_rhs_char);
                int original_len = strlen(trailing[lhs_index]);

                // Merge TRAILING(B) into TRAILING(A)
                for (int j = 0; j < strlen(trailing[rhs_index]); j++) {
                    AddToSet(trailing[lhs_index], trailing[rhs_index][j]);
                }

                if (strlen(trailing[lhs_index]) > original_len) {
                    changed = true;
                }
            }
        }
    } while (changed);


    // --- 6. Print Results ---
    printf("\n--- Calculated Sets ---\n");
    for (int i = 0; i < number_of_non_terminals; i++) {
        printf("LEADING(%c) = { ", non_terminals_used[i]);
        for (int j = 0; j < strlen(leading[i]); j++) {
            printf("%c%s", leading[i][j], (j == strlen(leading[i]) - 1) ? "" : ", ");
        }
        printf(" }\n");
    }

    printf("\n");

    for (int i = 0; i < number_of_non_terminals; i++) {
        printf("TRAILING(%c) = { ", non_terminals_used[i]);
        for (int j = 0; j < strlen(trailing[i]); j++) {
            printf("%c%s", trailing[i][j], (j == strlen(trailing[i]) - 1) ? "" : ", ");
        }
        printf(" }\n");
    }

    return 0;
}


// --- Helper Functions ---

void TakeInputOfProductions(production* prod) {
    char buffer[50];
    scanf("%s", buffer);
    char* lhs_ptr = strtok(buffer, "->");
    char* rhs_ptr = strtok(NULL, "->");
    if (lhs_ptr) prod->lhs = lhs_ptr[0];
    if (rhs_ptr) {
        strcpy(prod->rhs, rhs_ptr);
        prod->length_of_rhs = strlen(rhs_ptr);
    } else {
        prod->rhs[0] = '\0';
        prod->length_of_rhs = 0;
    }
}

bool IsNonTerminal(char test_character) {
    return test_character >= 'A' && test_character <= 'Z';
}

int FindNonTerminalIndex(char non_terminal) {
    for (int i = 0; i < number_of_non_terminals; i++) {
        if (non_terminals_used[i] == non_terminal) {
            return i;
        }
    }
    return -1;
}

void AddToSet(char* set, char symbol) {
    if (set == NULL || symbol == '\0' || symbol == '#') {
        return;
    }
    if (strchr(set, symbol) == NULL) {
        int len = strlen(set);
        set[len] = symbol;
        set[len + 1] = '\0';
    }
}
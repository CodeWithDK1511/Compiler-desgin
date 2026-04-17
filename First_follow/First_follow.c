#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_RHS_LEN 10
#define MAX_PRODS 30

typedef struct {
    char lhs;
    char rhs[MAX_RHS_LEN];
} Production;

// --- Global Variables ---
Production prods[MAX_PRODS];
int num_prods = 0;

char nts[26];          // Non-terminals used in the grammar
int num_nts = 0;
char first_sets[26][26];
char follow_sets[26][26];

// --- Helper Function Prototypes ---
int get_nt_index(char c);
bool is_non_terminal(char c);
bool add_to_set(char* set, char symbol);
bool has_epsilon(const char* first_set);
void compute_first_sets();
void compute_follow_sets();

int main(void) {
    printf("How many productions: ");
    scanf("%d", &num_prods);
    getchar(); // Consume newline

    // Read all productions and discover non-terminals
    for (int i = 0; i < num_prods; i++) {
        printf("\nEnter LHS for P%d: ", i + 1);
        scanf(" %c", &prods[i].lhs);
        printf("Enter RHS for P%d: ", i + 1);
        scanf("%s", prods[i].rhs);

        // Add LHS to non-terminal list if new
        if (get_nt_index(prods[i].lhs) == -1) {
            nts[num_nts++] = prods[i].lhs;
        }
    }

    // Initialize sets
    for (int i = 0; i < num_nts; i++) {
        first_sets[i][0] = '\0';
        follow_sets[i][0] = '\0';
    }

    compute_first_sets();
    compute_follow_sets();

    // --- Modified Print Results Section ---
    printf("\n--- FIRST Sets ---\n");
    for (int i = 0; i < num_nts; i++) {
        printf("FIRST(%c) = { ", nts[i]);
        int set_len = strlen(first_sets[i]);
        for (int j = 0; j < set_len; j++) {
            printf("%c", first_sets[i][j]);
            if (j < set_len - 1) {
                printf(", "); // Add comma and space if not the last element
            }
        }
        printf(" }\n");
    }

    printf("\n--- FOLLOW Sets ---\n");
    for (int i = 0; i < num_nts; i++) {
        printf("FOLLOW(%c) = { ", nts[i]);
        int set_len = strlen(follow_sets[i]);
        for (int j = 0; j < set_len; j++) {
            printf("%c", follow_sets[i][j]);
            if (j < set_len - 1) {
                printf(", "); // Add comma and space if not the last element
            }
        }
        printf(" }\n");
    }

    return 0;
}

// --- Logic Implementation ---

void compute_first_sets() {
    bool changed;
    do {
        changed = false;
        for (int i = 0; i < num_prods; i++) {
            int lhs_idx = get_nt_index(prods[i].lhs);
            char* rhs = prods[i].rhs;
            int rhs_len = strlen(rhs);
            bool all_nullable = true;

            for (int j = 0; j < rhs_len; j++) {
                char symbol = rhs[j];
                if (!is_non_terminal(symbol)) { // Terminal
                    if (add_to_set(first_sets[lhs_idx], symbol)) changed = true;
                    all_nullable = false;
                    break;
                } else { // Non-terminal
                    int rhs_nt_idx = get_nt_index(symbol);
                    for (int k = 0; first_sets[rhs_nt_idx][k] != '\0'; k++) {
                        if (first_sets[rhs_nt_idx][k] != '#') {
                            if (add_to_set(first_sets[lhs_idx], first_sets[rhs_nt_idx][k])) changed = true;
                        }
                    }
                    if (!has_epsilon(first_sets[rhs_nt_idx])) {
                        all_nullable = false;
                        break;
                    }
                }
            }
            if (all_nullable) {
                if (add_to_set(first_sets[lhs_idx], '#')) changed = true;
            }
        }
    } while (changed);
}

void compute_follow_sets() {
    // Rule 1: Place $ in FOLLOW(StartSymbol)
    int start_idx = get_nt_index(prods[0].lhs);
    add_to_set(follow_sets[start_idx], '$');

    bool changed;
    do {
        changed = false;
        for (int i = 0; i < num_prods; i++) {
            char* rhs = prods[i].rhs;
            int rhs_len = strlen(rhs);
            int lhs_idx = get_nt_index(prods[i].lhs);

            for (int j = 0; j < rhs_len; j++) {
                char B = rhs[j];
                if (!is_non_terminal(B)) continue;
                int b_idx = get_nt_index(B);

                // Rule 2: For A -> αBβ, add FIRST(β) - {#} to FOLLOW(B)
                bool beta_is_nullable = true;
                for (int k = j + 1; k < rhs_len; k++) {
                    char symbol_after = rhs[k];
                    beta_is_nullable = false;
                    if (!is_non_terminal(symbol_after)) { // Terminal
                        if (add_to_set(follow_sets[b_idx], symbol_after)) changed = true;
                        break;
                    } else { // Non-terminal
                        int nt_after_idx = get_nt_index(symbol_after);
                        for(int m = 0; first_sets[nt_after_idx][m] != '\0'; m++) {
                            if(first_sets[nt_after_idx][m] != '#') {
                                if(add_to_set(follow_sets[b_idx], first_sets[nt_after_idx][m])) changed = true;
                            }
                        }
                        if(!has_epsilon(first_sets[nt_after_idx])) break;
                        if(k == rhs_len - 1) beta_is_nullable = true; // Reached end
                    }
                }
                
                // Rule 3: For A -> αB or A -> αBβ (where β is nullable), add FOLLOW(A) to FOLLOW(B)
                if (beta_is_nullable) {
                    for(int k=0; follow_sets[lhs_idx][k] != '\0'; k++) {
                        if(add_to_set(follow_sets[b_idx], follow_sets[lhs_idx][k])) changed = true;
                    }
                }
            }
        }
    } while (changed);
}


// --- Helper Function Definitions ---

int get_nt_index(char c) {
    for (int i = 0; i < num_nts; i++) {
        if (nts[i] == c) return i;
    }
    return -1; // Not found
}

bool is_non_terminal(char c) {
    return c >= 'A' && c <= 'Z';
}

// Adds a symbol to a set (represented as a string), returns true if changed.
bool add_to_set(char* set, char symbol) {
    if (strchr(set, symbol) == NULL) { // If symbol is not already in the set
        int len = strlen(set);
        set[len] = symbol;
        set[len + 1] = '\0';
        return true;
    }
    return false;
}

bool has_epsilon(const char* first_set) {
    return strchr(first_set, '#') != NULL;
}
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_PRODUCTION_LENGTH 10
#define MAX_PRODUCTIONS 30

#define MAX 128

typedef struct production{
    char lhs;
    char rhs[MAX_PRODUCTION_LENGTH];
    int length_of_rhs;
} production;

production production_list[MAX_PRODUCTIONS];
int N = 0;

void TakeInputOfProductions(production* prod);
void PrintProduction(production* prod);

char CheckIfNonTerminal(char test_character);
int FindIndexOf(char test_character);
int FindIndexOfTerminal(char test_char);

char letters[26] = {'A','B','C','D','E','F','G','H','I','J','K','L','M','N','O','P','Q','R','S','T','U','V','W','X','Y','Z'};
char letters_used[26];

char terminals_used[MAX];
int number_of_terminals_used = 0;

int number_of_letters_used = 0;

char leading[MAX][MAX];
char trailing[MAX][MAX];

int opt[MAX][MAX];
// -2 is error
// -1 is <
// 0 is =
// 1 is >

int main(void)

{
    for(int i=0 ; i<MAX ; i++){
        for(int j=0 ; j<MAX ; j++){
            opt[i][j] = -2;
        }
    }
  
    printf("How many productions do u want to give : ");    
    scanf("%d", &N);
    getchar();
    
    printf("\n");
    
    for(int i=0 ; i<N ; i++){
	TakeInputOfProductions(&production_list[i]);
	//productions_checked[i] = 0;
    }
    
   // for(int i=0 ; i<MAX ; i++){
        //for(int j=0 ; j<MAX ; j++){
            leading[0][0] = '\0';
            trailing[0][0] = '\0';
        //}
    //}
    
    // finding distinct non terminals
    bool non_terminal_available = false;    
    for(int i=0 ; i<N ; i++){
        non_terminal_available = false;
        for(int j=0 ; j<i ; j++){
            if(production_list[i].lhs == production_list[j].lhs){
                non_terminal_available = true;
                break;
            } 
        }
        if(non_terminal_available == true){
            continue;
        }
        letters_used[number_of_letters_used] = production_list[i].lhs;
        //code_numbers[number_of_letters_used] = number_of_letters_used;
        number_of_letters_used++;
    }  
    
    // finding distinct terminals
    bool terminal_exist = false;
    char check_if_terminal;
    for(int i=0 ; i<N ; i++){
        for(int j=0 ; j<production_list[i].length_of_rhs ; j++){
            check_if_terminal = CheckIfNonTerminal(production_list[i].rhs[j]);
            if(check_if_terminal == 1){
                if(production_list[i].rhs[j] == '#'){
                    continue;
                } else{
                    terminal_exist = false;
                    for(int k=0 ; k<number_of_terminals_used ; k++){
                        if(terminals_used[k] == production_list[i].rhs[j]){
                            terminal_exist = true;
                            break;
                        }
                    }
                    if(terminal_exist == true){
                        continue;
                    }
                    terminals_used[number_of_terminals_used++] = production_list[i].rhs[j];
                    terminals_used[number_of_terminals_used] = '\0';
                }
            }
        }
    }
    terminals_used[number_of_terminals_used++] = '$';
    terminals_used[number_of_terminals_used] = '\0';
    
    char c;
    char d;
    int index = 0;
    int index_2;
    int n;    
    int n_2;
    
    int rhs_shift = 0;
    
    // finding leading     
    bool changed = false;            
    for(int i=0 ; i<N ; i++){
        rhs_shift = 0;
        c = CheckIfNonTerminal(production_list[i].rhs[0]);
        index = FindIndexOf(production_list[i].lhs);
        n = 0;
        while(leading[index][n] != '\0'){
            n++;
        }
        
  add : if(c == 1){
            terminal_exist = false;
            for(int j=0 ; j<n ; j++){
                if(leading[index][j] == production_list[i].rhs[rhs_shift]){
                    terminal_exist = true;
                    break;
                }
            }
            if(terminal_exist == true){
                continue; 
            }
            leading[index][n++] = production_list[i].rhs[rhs_shift];
            leading[index][n] = '\0';
            continue;
        }                 
        
        if(production_list[i].length_of_rhs == 1){            
            continue;
        }
        c = CheckIfNonTerminal(production_list[i].rhs[1]);
        if(c == 1){
            rhs_shift++;
            goto add;
        }
        continue;
    }
    
    again :     
    changed = false;    
    for(int i=0 ; i<N ; i++){
        c = CheckIfNonTerminal(production_list[i].rhs[0]);
        index = FindIndexOf(production_list[i].lhs);
        n = 0;
        while(leading[index][n] != '\0'){
            n++;
        }
        if((c == 1) || (c == production_list[i].lhs)){
            continue;
        }
        n_2 = 0;
        index_2 = FindIndexOf(c);
        while(leading[index_2][n_2] != '\0'){
            terminal_exist = false;
            for(int j=0 ; j<n ; j++){
                if(leading[index][j] == leading[index_2][n_2]){
                    terminal_exist = true;
                    break;
                }
            }
            if(terminal_exist == false){
                //printf("--> %d\n",n);
                leading[index][n++] = leading[index_2][n_2];
                leading[index][n] = '\0';
                changed = true;
            }
            n_2++;
        }        
    }
    
    if(changed == true){
         goto again;
    }
    
    // fiding trailing
    for(int i=0 ; i<N ; i++){
        rhs_shift = 0;
        c = CheckIfNonTerminal(production_list[i].rhs[production_list[i].length_of_rhs-1]);
        index = FindIndexOf(production_list[i].lhs);
        n = 0;
        while(trailing[index][n] != '\0'){
            n++;
        }
add_2 : if(c == 1){
            terminal_exist = false;
            for(int j=0 ; j<n ; j++){
                if(trailing[index][j] == production_list[i].rhs[production_list[i].length_of_rhs-1-rhs_shift]){
                    terminal_exist = true;
                    break;
                }
            }
            if(terminal_exist == true){
                continue;
            }
            trailing[index][n++] = production_list[i].rhs[production_list[i].length_of_rhs-1-rhs_shift];
            trailing[index][n] = '\0'; 
            continue;
        }
        if(production_list[i].length_of_rhs == 1){
            continue;
        }
        rhs_shift++;
        c = CheckIfNonTerminal(production_list[i].rhs[production_list[i].length_of_rhs-2]);
        if(c == 1){
            goto add_2;
        }
        continue;
    }
    
    again_2 : 
    changed = false;
    for(int i=0 ; i<N ; i++){
        c = CheckIfNonTerminal(production_list[i].rhs[production_list[i].length_of_rhs-1]);
        index = FindIndexOf(production_list[i].lhs);
        n = 0;
        while(trailing[index][n] != '\0'){
            n++;
        }
        if((c == 1) || (c == production_list[i].lhs)){
            continue;
        }
        n_2 = 0;
        index_2 = FindIndexOf(c);
        while(trailing[index_2][n_2] != '\0'){
            terminal_exist = false;
            for(int j=0 ; j<n ; j++){
                if(trailing[index][j] == trailing[index_2][n_2]){
                    terminal_exist = true;
                    break;
                }
            }
            if(terminal_exist == false){
                //printf("--> %d\n",n);
                trailing[index][n++] = trailing[index_2][n_2];
                trailing[index][n] = '\0';
                changed = true;
            }
            n_2++;
        }        
    }
    
    if(changed == true){
         goto again_2;
    }
    
    // printing result
    int print;    
    for(int i=0 ; i<number_of_letters_used ; i++){
        printf("LEADING{%c} = {",letters_used[i]);
        print = 0;
        while(leading[i][print] != '\0'){
            if(leading[i][print+1] == '\0'){
                printf("%c}\n", leading[i][print]);
            } else{
                printf("%c , ", leading[i][print]);
            }            
            print++;
        }
    }
    
    printf("\n\n");
    
    for(int i=0 ; i<number_of_letters_used ; i++){
        printf("TRAILING{%c} = {",letters_used[i]);
        print = 0;
        while(trailing[i][print] != '\0'){
            if(trailing[i][print+1] == '\0'){
                printf("%c}\n", trailing[i][print]);
            } else{
                printf("%c , ", trailing[i][print]);
            }            
            print++;
        }
    }
    
    printf("\n\n\n");
    
    
    int my_temp_index;
    
    // constructing precedence table
    for(int i=0 ; i<N ; i++){
        for(int j=0 ; j<production_list[i].length_of_rhs-1 ; j++){
            c = CheckIfNonTerminal(production_list[i].rhs[j]);            
            if(c == 1){
                if(production_list[i].rhs[j+1] == '\0'){
                    break;
                }
                index = FindIndexOfTerminal(production_list[i].rhs[j]);
                d = CheckIfNonTerminal(production_list[i].rhs[j+1]);
                if(d == 1){                    
                    index_2 = FindIndexOfTerminal(production_list[i].rhs[j+1]);
                    opt[index][index_2] = 0;
                    printf("[%c][%c] :: %d\n", terminals_used[index], terminals_used[index_2], opt[index][index_2]);
                    continue;
                } else{
                    my_temp_index = FindIndexOf(d);
                    n = 0;
                    while(leading[my_temp_index][n] != '\0'){
                        index_2 = FindIndexOfTerminal(leading[my_temp_index][n]);
                        opt[index][index_2] = -1;
                        n++;
                        printf("[%c][%c] :: %d\n", terminals_used[index], terminals_used[index_2], opt[index][index_2]);
                    }
                    if(production_list[i].rhs[j+2] == '\0'){
                        continue;
                    }
                    d = CheckIfNonTerminal(production_list[i].rhs[j+2]);
                    if(d == 1){
                        index_2 = FindIndexOfTerminal(production_list[i].rhs[j+2]);
                        opt[index][index_2] = 0;
                        printf("[%c][%c] :: %d\n", terminals_used[index], terminals_used[index_2], opt[index][index_2]);
                        continue;
                    }
                }                
            } else{
                if(production_list[i].rhs[j+1] == '\0'){
                    break;
                }
                d = CheckIfNonTerminal(production_list[i].rhs[j+1]);
                if(d == 1){
                    index_2 = FindIndexOfTerminal(production_list[i].rhs[j+1]);
                    my_temp_index = FindIndexOf(c);
                    n = 0;
                    while(trailing[my_temp_index][n] != '\0'){
                        index = FindIndexOfTerminal(trailing[my_temp_index][n]);
                        opt[index][index_2] = 1;                        
                        printf("[%c][%c] :: %d\n", terminals_used[index], terminals_used[index_2], opt[index][index_2]);
                        n++;
                    }
                    continue;
                }
            }
        }
    }
    
    // $ < leading(start symbol)
    n = 0;
    index = number_of_terminals_used-1;    
    while(leading[0][n] != '\0'){
        index_2 = FindIndexOfTerminal(leading[0][n]);
        opt[index][index_2] = -1;
        printf("[%c][%c] :: %d\n", terminals_used[index], terminals_used[index_2], opt[index][index_2]);
        n++;
    }
    
    // trailing(start symbol) > $
    n = 0;
    index_2 = number_of_terminals_used - 1;
    while(trailing[0][n] != '\0'){
        index = FindIndexOfTerminal(trailing[0][n]);
        opt[index][index_2] = 1;
        printf("[%c][%c] :: %d\n", terminals_used[index], terminals_used[index_2], opt[index][index_2]);
        n++;
    }
    
    printf("\n\n");
    
    
    
    printf("        ");
    for(int i=0 ; i<number_of_terminals_used ; i++){
        printf("%c    ", terminals_used[i]);
    }
    printf("\n");
    printf("        ");
    for(int i=0 ; i<number_of_terminals_used ; i++){
        printf("|    ");
    }
    printf("\n");
    printf("        ");
    for(int i=0 ; i<number_of_terminals_used ; i++){
        printf("|    ");
    }
    printf("\n\n");
    
    
    for(int i=0 ; i<number_of_terminals_used ; i++){
        printf("%c --- ", terminals_used[i]); 
        for(int j=0 ; j<number_of_terminals_used ; j++){
            if(opt[i][j] < 0){
                printf(" %d  " , opt[i][j]);
            } else{
                printf("  %d  " , opt[i][j]);
            }
            
        }
        printf("\n");
    }
    
    printf("\n\n");
    
    // checking if string can be parsed
    char stack[MAX];
    stack[0] = '$';
    stack[1] = '\0';
    int stack_index = 0;
    
    printf("Enter the string : ");
    char test_string[MAX];
    scanf("%s", test_string);
    int l = strlen(test_string);
    test_string[l++] = '$';
    test_string[l] = '\0';
    int string_index = 0;
    
    int temp_index;
    
    while(1){
        if((stack[stack_index] == test_string[string_index]) && (stack[stack_index] == '$')){
            printf("YES, %s can be parsed\n", test_string);
            exit(0);
        }
        //printf("-->%c\n", stack[stack_index]);
        index = FindIndexOfTerminal(stack[stack_index]);
        index_2 = FindIndexOfTerminal(test_string[string_index]);
        if(opt[index][index_2] == -2){
            printf("NO, %s can NOT be parsed\n", test_string);
            exit(0);
        } else if(opt[index][index_2] == 1){
            stack[stack_index--] = '\0';
            temp_index = FindIndexOfTerminal(stack[stack_index]);
            while((opt[temp_index][index] != -1) && (stack[stack_index] != '$')){
                index = temp_index;
                stack[stack_index--] = '\0';
                temp_index = FindIndexOfTerminal(stack[stack_index]);
            }
            continue;
        } else{
            stack[++stack_index] = test_string[string_index];
            string_index++;
            stack[stack_index+1] = '\0';
            continue;
        }
    }
}

void TakeInputOfProductions(production* prod){
    printf("Enter the lhs of production : ");
    scanf(" %c", &prod->lhs);
    printf("Enter the rhs of production : ");
    scanf("%s", prod->rhs);
    printf("\n");
    prod->length_of_rhs = strlen(prod->rhs);
    return;
}

void PrintProduction(production* prod){
    printf("%c ----> %s\n", prod->lhs, prod->rhs);
    return;
}

char CheckIfNonTerminal(char test_character){
    for(int i=0 ; i<26 ; i++){
        if(test_character == letters[i]){
            return letters[i];
        }
    }
    return 1;
}

int FindIndexOf(char test_character){
    for(int i=0 ; i<number_of_letters_used ; i++){
        if(test_character == letters_used[i]){
            return i;
        }
    }
    return 27;
}

int FindIndexOfTerminal(char test_char){
    for(int i=0 ; i<number_of_terminals_used ; i++){
        if(test_char == terminals_used[i]){
            return i;
        }
    }
    return 27;
}

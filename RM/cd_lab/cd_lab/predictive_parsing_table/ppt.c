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

production fake;


production production_list[MAX_PRODUCTIONS];
int productions_checked[MAX_PRODUCTIONS];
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

int code_numbers[26] = {-1};
int number_of_letters_used = 0;

char first[26][26];
char follow[26][26];

production ppt[MAX][MAX];
int r_ppt;
int c_ppt;

int main(void)

{   
    fake.length_of_rhs = 0;
    for(int i=0 ; i<MAX ; i++){
        for(int j=0 ; j<MAX ; j++){
            ppt[i][j] = fake;
        }
    }

    for(int i=0 ; i<26 ; i++){
        first[i][0] = '\0';
        follow[i][0] = '\0';
    }
    follow[0][0] = '$';
    follow[0][1] = '\0';

    printf("How many productions do u want to give : ");    
    scanf("%d", &N);
    getchar();
    
    printf("\n");
    
    for(int i=0 ; i<N ; i++){
	TakeInputOfProductions(&production_list[i]);
	productions_checked[i] = 0;
    }
    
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
        code_numbers[number_of_letters_used] = number_of_letters_used;
        number_of_letters_used++;
    }
    r_ppt = number_of_letters_used;
    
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
    
    c_ppt = number_of_terminals_used;
    
    //for(int i=0 ; i<number_of_terminals_used ; i++){
      //  printf("%c\n", terminals_used[i]);
   // }
    
    
    char c;
    int index;
    int index_2;
    int n = 0;
    int n_2 = 0;
    
    terminal_exist = false;
    
    for(int i=0 ; i<N ; i++){
        if(productions_checked[i] == 1){
            continue;
        }
        c = CheckIfNonTerminal(production_list[i].rhs[0]);
        if(c == 1){
            index = FindIndexOf(production_list[i].lhs);
            terminal_exist = false;
            n = 0;
            while(first[index][n] != '\0'){
                if(first[index][n] == production_list[i].rhs[0]){
                    terminal_exist = true;
                    break;
                }
                n++;
            }
            productions_checked[i] = 1;            
            if(terminal_exist == true){
                continue;
            }else{
                first[index][n++] = production_list[i].rhs[0];
                first[index][n] = '\0';                
            }
            
        }
    }
    
    bool dollar_exist = false;
    
    int rhs_index = 0;
    
    bool changed = false;
    
    again : 
    
    changed = false;
    
    for(int i=0 ; i<N ; i++){       
        if(production_list[i].lhs == production_list[i].rhs[0]){
            continue;
        }
        rhs_index = 0;
        c = CheckIfNonTerminal(production_list[i].rhs[rhs_index]);
check : if(c != 1){
            index = FindIndexOf(production_list[i].lhs);
            index_2 = FindIndexOf(production_list[i].rhs[rhs_index]);
            
            // add elements of first of index_2 to first of index
            n = 0;
            n_2 = 0;
            while(first[index][n] != '\0'){
                n++;
            }
            while(first[index_2][n_2] != '\0'){
                terminal_exist = false;
                for(int j=0 ; j<n ; j++){
                    if(first[index][j] == first[index_2][n_2]){
                        terminal_exist = true;
                        break;
                    }
                }
                if(terminal_exist == false){
                    first[index][n++] = first[index_2][n_2];
                    first[index][n] = '\0'; 
                    changed = true;
                }
                n_2++;
            }
            
            
            //check if $ is in first of index_2
            n = 0;            
            dollar_exist = false;
            while(first[index_2][n] != '\0'){
                if(first[index_2][n] == '#'){
                    dollar_exist = true;
                    break;
                }
                n++;
            }
            if(dollar_exist == true){
                rhs_index++;
                if(production_list[i].rhs[rhs_index] == '\0'){
		    continue;
		}
                c = CheckIfNonTerminal(production_list[i].rhs[rhs_index]);
                if(c == 1){
                    index = FindIndexOf(production_list[i].lhs);
                    terminal_exist = false;
                    n = 0;
                    while(first[index][n] != '\0'){
                        if(first[index][n] == production_list[i].rhs[rhs_index]){
                            terminal_exist = true;
                            break;
                        }
                        n++;
                    }
                    productions_checked[i] = 1;            
                    if(terminal_exist == true){
                        continue;
                    }else{
                        first[index][n++] = production_list[i].rhs[rhs_index];
                        first[index][n] = '\0';     
                        changed = true;
                    }
                } else{
                    goto check;
                }
                
            } else{
                productions_checked[i] = 1;
            }
        }
    }
    
    if(changed == true){
        goto again;
    }
    
    int z = 0; 
    
    char d;
    
    // follow
    for(int i=0 ; i<N ; i++){
        for(int j=1 ; j<production_list[i].length_of_rhs ; j++){
            c = CheckIfNonTerminal(production_list[i].rhs[j]);
            if(c == 1){
                d = CheckIfNonTerminal(production_list[i].rhs[j-1]);
                if(d != 1){
                    index = FindIndexOf(d);
                    n = 0;
                    terminal_exist = false;
                    while(follow[index][n] != '\0'){
                        if(follow[index][n] == production_list[i].rhs[j]){
                            terminal_exist = true;
                            break;
                        }
                        n++;
                    }
                    if(terminal_exist == true){
                        continue;
                    }
                    follow[index][n++] = production_list[i].rhs[j];
                    follow[index][n] = '\0';
                }
            }
        }
    }
    
    int rhs_shift = 1;
    
    for(int i=0 ; i<N ; i++){
        for(int j=0 ; j<production_list[i].length_of_rhs ; j++){
            rhs_shift = 1;
            c = CheckIfNonTerminal(production_list[i].rhs[j]);
            if(c != 1){
        again_2 : d = CheckIfNonTerminal(production_list[i].rhs[j+rhs_shift]);
                if(d != 1){
                    index = FindIndexOf(c);
                    index_2 = FindIndexOf(d);
                    n = 0;
                    while(follow[index][n] != '\0'){
                        n++;
                    }
                    n_2 = 0;
                    dollar_exist = false;
                    terminal_exist = false;
                    while(first[index_2][n_2] != '\0'){
                        if(first[index][n_2] == '#'){
                            dollar_exist = true;
                            continue;
                        }
                        for(int k=0 ; k<n ; k++){
                            if(follow[index][k] == first[index_2][n_2]){
                                terminal_exist = true;
                                break;
                            }
                        }
                        if(terminal_exist == true){
                            terminal_exist = false;
                            n_2++;
                            continue;
                        } else{
                            if(first[index_2][n_2] != '#'){
                                follow[index][n++] = first[index_2][n_2];
                                follow[index][n] = '\0';                                
                            }                        
                            n_2++;
                        }
                        
                    }
                    if(dollar_exist == true){
                        rhs_shift++;
                        d = CheckIfNonTerminal(production_list[i].rhs[j+rhs_shift]);
                        if(d == 1){
                            terminal_exist = false;
                            for(int k=0 ; k<n ; k++){
                                if(follow[index][k] == production_list[i].rhs[j+rhs_shift]){
                                    terminal_exist = true;
                                    break;
                                }
                            }
                            follow[index][n++] = production_list[i].rhs[j+rhs_shift];
                            follow[index][n] = '\0';
                        } else{
                            goto again_2;
                        }
                    }                    
                }
            }
        }
    }
    
    int rhs_new_shift = 0;
    
    for(int i=0 ; i<N ; i++){      
        rhs_new_shift = 0;
 come : c = CheckIfNonTerminal(production_list[i].rhs[production_list[i].length_of_rhs - 1 - rhs_new_shift]);
        if(c != 1){
            n = 0;
            n_2 = 0;
            index = FindIndexOf(c);
            while(follow[index][n] != '\0'){                
                n++;
            }
            index_2 = FindIndexOf(production_list[i].lhs);
            while(follow[index_2][n_2] != '\0'){
                terminal_exist = false;
                for(int j=0 ; j<n ; j++){
                    if(follow[index][j] == follow[index_2][n_2]){
                        terminal_exist = true;
                        break;
                    }
                }
                if(terminal_exist == true){
                    n_2++;
                    continue;
                }
                follow[index][n++] = follow[index_2][n_2];
                follow[index][n] = '\0';
                n_2++;
            }
            
            // check if dollar is there in right most
            n = 0;
            while(first[index][n] != '\0'){
                dollar_exist = false;
                if(first[index][n] == '#'){
                    dollar_exist = true;
                    break;
                }
                n++;
            }
            if(dollar_exist == true){
                rhs_new_shift++;
                goto come;
            }
        }
    }
    
    
    // printf first and follow
    for(int i=0 ; i<number_of_letters_used ; i++){
        printf("FIRST{%c} = {",letters_used[i]);
        z = 0;
        while(first[i][z] != '\0'){
            if(first[i][z+1] == '\0'){
                printf("%c}\n", first[i][z]);
            } else{
                printf("%c , ", first[i][z]);
            }
            z++;
        }
    }
    
    printf("\n\n");
    
    for(int i=0 ; i<number_of_letters_used ; i++){
        printf("FOLLOW{%c} = {", letters_used[i]);
        z = 0;
        while(follow[i][z] != '\0'){
            if(follow[i][z+1] == '\0'){
                printf("%c}\n", follow[i][z]);
            } else{
                printf("%c , ", follow[i][z]);
            }
            z++;
        }
    }
    
    
    char temp_first[MAX];
    int length_of_temp_first = 0;
    temp_first[0] = '\0';
    int index_of_terminal;
    int temp_length = 0;
    
    bool hash_exist = false;
    
    int shift = 0;
    
    int insert = 0;
    
    // we have first and follow
    // contructing predictive parsing table
    for(int i=0 ; i<N ; i++){
        shift = 0;
        temp_length =  0;
        temp_first[0] = '\0';
        index = FindIndexOf(production_list[i].lhs);
come_here : c = CheckIfNonTerminal(production_list[i].rhs[shift]);
        if(c == 1){            
            //check if exist
            terminal_exist = false;
            for(int j=0 ; j<temp_length ; j++){
                if(temp_first[j] == production_list[i].rhs[shift]){
                    terminal_exist = true;
                    break;
                }
            }
            if(terminal_exist == false){
                temp_first[temp_length++] = production_list[i].rhs[shift];
                temp_first[temp_length] = '\0';
            }
        } else{
            n = 0;
            index_2 = FindIndexOf(production_list[i].rhs[shift]);
            hash_exist = false;
            while(first[index_2][n] != '\0'){                
                if(first[index_2][n] == '#'){
                    hash_exist = true;
                }
                terminal_exist = false;
                for(int j=0 ; j<temp_length ; j++){
                    if(temp_first[j] == first[index_2][n]){
                        terminal_exist = true;
                        break;
                    }
                }
                if(terminal_exist == true){
                    n++;
                    continue;
                }
                temp_first[temp_length++] = first[index_2][n];
                n++;
            }
            temp_first[temp_length] = '\0';
            if(hash_exist == true){
                shift++;
                goto come_here;
            }
        }
        
        // now we have temp first for i production
        hash_exist = false;
        for(int j=0 ; j<temp_length ; j++){
            if(temp_first[j] == '#'){
                hash_exist = true;
                break;
            }
        }
        
                                  
        for(int j=0 ; j<temp_length ; j++){
            insert = 0;                
            index_of_terminal = FindIndexOfTerminal(temp_first[j]);
            if(index_of_terminal == 27){
                continue;
            }            
            ppt[index][index_of_terminal] = production_list[i];
            printf("[%c][%c] :: ", letters_used[index] , terminals_used[index_of_terminal]);
            PrintProduction(&ppt[index][index_of_terminal]);
            
        }
        
        if(hash_exist == true){
            n = 0;
            while(follow[index][n] != '\0'){
                insert = 0;
                index_of_terminal = FindIndexOfTerminal(follow[index][n]);                
                ppt[index][index_of_terminal] = production_list[i];
                n++;
                printf("[%c][%c] :: ", letters_used[index] , terminals_used[index_of_terminal]);
                PrintProduction(&ppt[index][index_of_terminal]);
                
            }
        }                                                                
    }
    
    printf("\n\n\n");
    
    // we have parsing table  
    // checking if input string can be parsed through this grammer
    char start_symbol = letters_used[0];
    char stack[MAX];
    stack[0] = '$';
    stack[1] = start_symbol;
    stack[2] = '\0';
    int stack_index = 1;
    
    char string[MAX];
    printf("Enter the string : ");
    scanf("%s", string);
    int length_of_string = strlen(string);
    string[length_of_string++] = '$';
    string[length_of_string] = '\0';
    int string_index = 0;
    
    while(1){
        if(stack[stack_index] == string[string_index]){
            if(stack[stack_index] == '$'){
                printf("\n\nYES , String can be parsed\n");
                exit(0);
            } else{
                stack[stack_index--] ='\0';
                string_index++;
                continue;
            }            
        }
        c = CheckIfNonTerminal(stack[stack_index]);
        if(c == 1){
            printf("\n\nNO , String can NOT be parsed\n");
            exit(1);
        }
        index = FindIndexOf(c);
        index_of_terminal = FindIndexOfTerminal(string[string_index]);
        
        if(ppt[index][index_of_terminal].length_of_rhs == 0){
            printf("\n\nNO , String can NOT be parsed\n");
            exit(2);
        }
        
        if(ppt[index][index_of_terminal].rhs[0] == '#'){
            stack[stack_index--] = '\0';
            continue;
        }
        for(int i=ppt[index][index_of_terminal].length_of_rhs-1 ; i>=0 ; i--){ 
            stack[stack_index++] = ppt[index][index_of_terminal].rhs[i];
        }
        stack[stack_index--] = '\0';
        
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

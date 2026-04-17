#include <stdio.h>
#include <stdlib.h>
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

production temp;

typedef struct states{
    int current_state_number;
    production list[MAX];
    int status[MAX];
    int number_of_productions_in_this_state;
    int number_lhs;
    char letter_rhs;
} states;

typedef struct box{
    char action;
    int number;
} box;

char first[26][26];
char follow[26][26];

box table[MAX][MAX];
int r_table = 0;
int c_table = 0;

production production_list[MAX_PRODUCTIONS];
int N = 0;

int FindShiftState(char test , production* prod);
int FindGotoState(char test , production *prod);

int FindProductionNumber(char lhs , char rhs[MAX]);

int productions_checked[MAX_PRODUCTIONS];

void PrintBox(box* bo);

void TakeInputOfProductions(production* prod);
void PrintProduction(production* prod);

void AddProduction(char t_lhs , char r_rhs[]);

char CheckIfNonTerminal(char test_character);
int FindIndexOf(char test_character);
int FindIndexOfTerminal(char test_char);

void ResetState(states* stat);

bool IsProductionEqual(production* prod_1 , char test_l , char test_r[]);
bool IsStateExist(states* stat);

char letters[26] = {'A','B','C','D','E','F','G','H','I','J','K','L','M','N','O','P','Q','R','S','T','U','V','W','X','Y','Z'};
char letters_used[26];
int number_of_letters_used = 0;

char terminals_used[MAX];
int number_of_terminals_used = 0;

states list_of_states[MAX];
int number_of_states = 0;

void PrintState(states* stat);

char input_string[MAX];
int string_index = 0;
int length_of_input_string;

char stack[MAX];
int stack_index = 0;

int main(void)

{
    for(int i=0 ; i<MAX ; i++){
        for(int j=0 ; j<MAX ; j++){
            table[i][j].action = '\0';
            table[i][j].number = -2;
        }
    }    
    
    for(int i=0 ; i<26 ; i++){
        first[i][0] = '\0';
        follow[i][0] = '\0';
    }
    follow[0][0] = '$';
    follow[0][1] = '\0';

    
    temp.lhs = '\0';
    temp.rhs[0] = '\0';
    temp.length_of_rhs = 0;

    for(int i=0 ; i<MAX ; i++){
        list_of_states[i].number_of_productions_in_this_state = 0;
        for(int j=0 ; j<MAX ; j++){
            list_of_states[i].status[j] = -1;
        } 
    }
    for(int i=0 ; i<N ; i++){
        productions_checked[i] = 0;
    }
    /*
    printf("How many productions do u want to give : ");    
    scanf("%d", &N);
    getchar();
    
    printf("\n");
    
    for(int i=0 ; i<N ; i++){
	TakeInputOfProductions(&production_list[i]);
    }
    */
    
    // productions are : 
    // E -> E+T
    // E -> T
    // T -> T*F
    // T -> F
    // F -> (E)
    // F -> i
    AddProduction('E',"E+T");
    AddProduction('E',"T");
    AddProduction('T',"T*F");
    AddProduction('T',"F");
    AddProduction('F',"(E)");
    AddProduction('F',"i");
    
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
    
    // finding first and follow of non temrinals
    
    char c;
    int index;
    int index_2;
    int n = 0;
    int n_2 = 0;
    
    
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
    
    printf("\n\n");
    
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
    
    // constructing slr 
    
    // adding new start symbol
    char add[MAX];
    add[0] = letters_used[0];
    add[1] = '\0';
    AddProduction('Z',add);
    
    // initializing I0
    list_of_states[number_of_states].list[0] = production_list[N-1];
    list_of_states[number_of_states].list[0].rhs[1] = list_of_states[number_of_states].list[0].rhs[0];
    list_of_states[number_of_states].list[0].rhs[0] = '.';
    list_of_states[number_of_states].list[0].rhs[2] = '\0';
    list_of_states[number_of_states].list[0].length_of_rhs = 2;
    list_of_states[number_of_states].number_lhs = '0';
    list_of_states[number_of_states].letter_rhs = letters_used[0];
    list_of_states[number_of_states++].number_of_productions_in_this_state = 1;
    
    for(int i=0 ; i<N ; i++){
        PrintProduction(&production_list[i]);
    }
    printf("\n\n");
    
    
    char check;
    bool production_exist = -1;
    
    char pass_rhs[MAX];
    int pass_helper = 0;
     
     
    // inititalizing I0 again
    list_of_states[0].number_lhs = -1;
    list_of_states[0].current_state_number = 0;
    for(int j=0 ; j<list_of_states[0].number_of_productions_in_this_state ; j++){
        for(int k=0 ; k<list_of_states[0].list[j].length_of_rhs ; k++){
            if(list_of_states[0].list[j].rhs[k] == '.'){
                if(list_of_states[0].list[j].rhs[k+1] == '\0'){
                    break;
                }
                check = CheckIfNonTerminal(list_of_states[0].list[j].rhs[k+1]);
                if(check != 1){
                    for(int l=0 ; l<N ; l++){
                        if(production_list[l].lhs == check){
                            production_exist = false;                                        
                            for(int m=0 ; m<list_of_states[0].number_of_productions_in_this_state ; m++){
                                pass_rhs[0] = '\0';
                                pass_helper = 0;
                                for(int p=1 ; p<list_of_states[0].list[m].length_of_rhs ; p++){
                                    pass_rhs[pass_helper++] = list_of_states[0].list[m].rhs[p];
                                }
                                pass_rhs[pass_helper] = '\0';
                                production_exist = IsProductionEqual(&production_list[l],list_of_states[0].list[m].lhs,pass_rhs);
                                if(production_exist == true){
                                    break;
                                }
                            }
                            if(production_exist == true){
                                continue;
                            }                                      
                            list_of_states[0].list[list_of_states[0].number_of_productions_in_this_state] = production_list[l];
                            for(int m=production_list[l].length_of_rhs ; m>0 ; m--){
                                list_of_states[0].list[list_of_states[0].number_of_productions_in_this_state].rhs[m] = list_of_states[0].list[list_of_states[0].number_of_productions_in_this_state].rhs[m-1];                                            
                            }
                            list_of_states[0].list[list_of_states[0].number_of_productions_in_this_state].rhs[0] = '.';
                            list_of_states[0].list[list_of_states[0].number_of_productions_in_this_state].length_of_rhs++;
                            list_of_states[0].list[list_of_states[0].number_of_productions_in_this_state].rhs[list_of_states[0].list[list_of_states[0].number_of_productions_in_this_state].length_of_rhs] = '\0';
                            list_of_states[0].number_of_productions_in_this_state++;
                        }
                    }                                 
                }
            } 
        }
    }    
    
    // now we have I0
    
    int copy = 0;
    char letter;
    
    
    
    bool state_added = false;
    
    int shift_dot = 0;
    
    bool do_it_again = false;
    
    bool state_exist = false;
    
    char check_2;
    char check_3 = '\0';        
    
    
    // finding other states I
    for(int i=0 ; i<number_of_states ; i++){
here : copy = 0;
        state_added = false;
        for(int j=0 ; j<list_of_states[i].number_of_productions_in_this_state ; j++){
            for(int k=0 ; k<list_of_states[i].list[j].length_of_rhs ; k++){
                if(list_of_states[i].list[j].rhs[k] == '.'){
                    if(list_of_states[i].list[j].rhs[k+1] == '\0'){ 
                        break;
                    }                    
                    check = CheckIfNonTerminal(list_of_states[i].list[j].rhs[k+1]);
                    check_2 = list_of_states[i].list[j].rhs[k+1];
                    if(list_of_states[i].status[j] == -1){
                        if(copy != 0){
                            if(check_2 != letter){
                                do_it_again = true;
                                break;
                            }
                        }
                        list_of_states[i].status[j] = 0;
                        copy++;
                        list_of_states[number_of_states].list[list_of_states[number_of_states].number_of_productions_in_this_state] = list_of_states[i].list[j];
                        shift_dot = 0;
                        while(list_of_states[number_of_states].list[list_of_states[number_of_states].number_of_productions_in_this_state].rhs[shift_dot] != '.'){
                            shift_dot++;
                        }
                        list_of_states[number_of_states].letter_rhs = check_2;
                        list_of_states[number_of_states].list[list_of_states[number_of_states].number_of_productions_in_this_state].rhs[shift_dot] = list_of_states[number_of_states].list[list_of_states[number_of_states].number_of_productions_in_this_state].rhs[shift_dot+1];
                        list_of_states[number_of_states].list[list_of_states[number_of_states].number_of_productions_in_this_state].rhs[shift_dot+1] = '.';                       
                        list_of_states[number_of_states].number_of_productions_in_this_state++;                        
                        letter = check_2;
                        state_added = true;
                        break;
                    }
                }                
            }
                        
            if(do_it_again == true){
                continue;
            }
            
            for(int k=0 ; k<list_of_states[number_of_states].list[list_of_states[number_of_states].number_of_productions_in_this_state-1].length_of_rhs ; k++){
                if(list_of_states[number_of_states].list[list_of_states[number_of_states].number_of_productions_in_this_state-1].rhs[k] == '.'){
                    if(list_of_states[number_of_states].list[list_of_states[number_of_states].number_of_productions_in_this_state-1].rhs[k+1] == '\0'){
                        break;
                    }
                    check_3 = CheckIfNonTerminal(list_of_states[number_of_states].list[list_of_states[number_of_states].number_of_productions_in_this_state-1].rhs[k+1]);
                    if(check_3 == 1){
                        break;
                    }
                    for(int l=0 ; l<N ; l++){
                        if(production_list[l].lhs == check_3){
                            production_exist = false;
                            for(int m=0 ; m<list_of_states[number_of_states].number_of_productions_in_this_state ; m++){
                                pass_rhs[0] = '\0';
                                pass_helper = 0;
                                for(int p=1 ; p<list_of_states[number_of_states].list[m].length_of_rhs ; p++){
                                    pass_rhs[pass_helper++] = list_of_states[number_of_states].list[m].rhs[p];
                                }                                
                                pass_rhs[pass_helper] = '\0';
                                production_exist = IsProductionEqual(&production_list[l],list_of_states[number_of_states].list[m].lhs,pass_rhs);
                                if(production_exist == true){
                                    break;
                                }
                            }
                            if(production_exist == true){
                                continue;
                            }
                            list_of_states[number_of_states].list[list_of_states[number_of_states].number_of_productions_in_this_state] = production_list[l];
                            for(int m=production_list[l].length_of_rhs ; m>0 ; m--){
                                list_of_states[number_of_states].list[list_of_states[number_of_states].number_of_productions_in_this_state].rhs[m] = list_of_states[number_of_states].list[list_of_states[number_of_states].number_of_productions_in_this_state].rhs[m-1];
                            }
                            list_of_states[number_of_states].list[list_of_states[number_of_states].number_of_productions_in_this_state].rhs[0] = '.';
                            list_of_states[number_of_states].list[list_of_states[number_of_states].number_of_productions_in_this_state].length_of_rhs++;
                            list_of_states[number_of_states].number_of_productions_in_this_state++;
                        }
                    }
                }
            }
            
            for(int k=0 ; k<list_of_states[number_of_states].number_of_productions_in_this_state ; k++){
                for(int l=0 ; l<list_of_states[number_of_states].list[k].length_of_rhs ; l++){
                    if(list_of_states[number_of_states].list[k].rhs[l] == '.'){
                        if(list_of_states[number_of_states].list[k].rhs[l+1] == '\0'){
                            break;
                        }
                        check_3 = CheckIfNonTerminal(list_of_states[number_of_states].list[k].rhs[l+1]);
                        if(check_3 == 1){
                            break;
                        }
                        for(int u=0 ; u<N ; u++){
                            if(production_list[u].lhs == check_3){
                                production_exist = false;
                                for(int m=0 ; m<list_of_states[number_of_states].number_of_productions_in_this_state ; m++){
                                    pass_rhs[0] = '\0';
                                    pass_helper = 0;
                                    for(int p=1 ; p<list_of_states[number_of_states].list[m].length_of_rhs ; p++){
                                        pass_rhs[pass_helper++] = list_of_states[number_of_states].list[m].rhs[p];
                                    }                                
                                    pass_rhs[pass_helper] = '\0';                                    
                                    production_exist = IsProductionEqual(&production_list[u],list_of_states[number_of_states].list[m].lhs,pass_rhs);
                                    if(production_exist == true){
                                        break;
                                    }
                                }
                                if(production_exist == true){
                                    continue;
                                }
                                list_of_states[number_of_states].list[list_of_states[number_of_states].number_of_productions_in_this_state] = production_list[u];
                                for(int m=production_list[u].length_of_rhs ; m>0 ; m--){
                                    list_of_states[number_of_states].list[list_of_states[number_of_states].number_of_productions_in_this_state].rhs[m] = list_of_states[number_of_states].list[list_of_states[number_of_states].number_of_productions_in_this_state].rhs[m-1];
                                }
                                list_of_states[number_of_states].list[list_of_states[number_of_states].number_of_productions_in_this_state].rhs[0] = '.';
                                list_of_states[number_of_states].list[list_of_states[number_of_states].number_of_productions_in_this_state].length_of_rhs++;
                                list_of_states[number_of_states].number_of_productions_in_this_state++;
                            }
                        }
                    }
                }
            }
        }
        
        if(state_added == true){
            state_exist = false;
            state_exist = IsStateExist(&list_of_states[number_of_states]);
            if(state_exist == true){
                ResetState(&list_of_states[number_of_states]);                
                continue;
            }            
            if(state_exist == false){
                list_of_states[number_of_states].current_state_number = number_of_states;
                list_of_states[number_of_states++].number_lhs = i;
            }            
        }
        if(do_it_again == true){
            letter = '\0';
            do_it_again = false;
            goto here;
        }
    }
    

    printf("\n\n");    
    for(int i=0 ; i<number_of_states ; i++){
        PrintState(&list_of_states[i]);
        printf("\n");
    }          
    printf("\nNumber of States = %d\n", number_of_states);
    
    
    
    // generating table
    
    // assigning number of rows and coloums
    c_table = number_of_terminals_used + number_of_letters_used;
    r_table = number_of_states;
        
    printf("\n");
    
    int test_number;
    
    int n_follow = 0;
    char find_follow_of;
    
    int index_of_prod;
    
    for(int i=0 ; i<number_of_states ; i++){
        for(int j=0 ; j<list_of_states[i].number_of_productions_in_this_state ; j++){
            for(int k=0 ; k<list_of_states[i].list[j].length_of_rhs ; k++){
                if(list_of_states[i].list[j].rhs[k] == '.'){
                    if(list_of_states[i].list[j].rhs[k+1] == '\0'){
                        // reduce action
                        if(list_of_states[i].list[j].lhs == 'Z'){
                            index = FindIndexOfTerminal('$');
                            table[i][index].action = 'a';
                            table[i][index].number = 7;
                            printf("%d $ :: ", i);
                            PrintBox(&table[i][index]);                            
                            break;
                        }
                        pass_rhs[0] = '\0';
                        pass_helper = 0;
                        for(int l=0 ; l<list_of_states[i].list[j].length_of_rhs-1 ; l++){
                            pass_rhs[pass_helper++] = list_of_states[i].list[j].rhs[l];
                        }
                        pass_rhs[pass_helper] = '\0';
                        index_of_prod = FindProductionNumber(list_of_states[i].list[j].lhs,pass_rhs);
                        pass_rhs[0] = '\0';
                        pass_helper = 0;
                        find_follow_of = list_of_states[i].list[j].lhs;
                        index = FindIndexOf(find_follow_of);
                        n_follow = 0;
                        while(follow[index][n_follow] != '\0'){
                            index_2 = FindIndexOfTerminal(follow[index][n_follow]);
                            if(table[i][index_2].action == '\0'){
                                table[i][index_2].action = 'r';
                                table[i][index_2].number = index_of_prod + 1;
                                printf("%d %c :: ", i, terminals_used[index_2]);
                                PrintBox(&table[i][index_2]);
                            }
                            n_follow++;
                        } 
                        break;
                    }
                    c = CheckIfNonTerminal(list_of_states[i].list[j].rhs[k+1]);
                    if(c != 1){
                        // goto action
                        index = FindIndexOf(c);
                        test_number = FindShiftState(c,&list_of_states[i].list[j]);
                        if(table[i][index+number_of_terminals_used].action != '\0'){
                            break;
                        }
                        table[i][index+number_of_terminals_used].action = 'g';
                        table[i][index+number_of_terminals_used].number = test_number;
                        printf("%d %c :: ", i, c);
                        PrintBox(&table[i][index+number_of_terminals_used]);
                        break;
                    }
                    // shift action
                    index = FindIndexOfTerminal(list_of_states[i].list[j].rhs[k+1]);
                    test_number = FindShiftState(list_of_states[i].list[j].rhs[k+1],&list_of_states[i].list[j]);
                    if(table[i][index].action != '\0'){
                            break;
                    }
                    table[i][index].action = 's';
                    table[i][index].number = test_number;
                    printf("%d %c :: ", i, list_of_states[i].list[j].rhs[k+1]);
                    PrintBox(&table[i][index]);
                    break;
                }
            }
        }
    }
    
    printf("\n\n");
    
    // parsing the string
    printf("Enter the string you want to parse : ");
    scanf("%s", input_string);
    /*
    input_string[0] = 'i';
    input_string[1] = '*';
    input_string[2] = 'i';
    input_string[3] = '+';
    input_string[4] = 'i';
    */
    /*
    input_string[0] = '(';
    input_string[1] = 'i';
    input_string[2] = '+';
    input_string[3] = 'i';
    input_string[4] = '*';
    input_string[5] = 'i';
    input_string[6] = ')';
    */
    length_of_input_string = strlen(input_string);
    input_string[length_of_input_string++] = '$';
    input_string[length_of_input_string] = '\0';
    
    char my_string[MAX];
    for(int i=0 ; i<=length_of_input_string ; i++){
        my_string[i] = input_string[i];
    }
    
    stack[0] = '0';
    stack[1] = '\0';
    
    char test_char = stack[0];
    
    int stack_number = test_char - '0';
    char string_letter = input_string[0];
    
    int index_3;
    
    while(true){        
        stack_number = stack[stack_index] - '0';
        string_letter = input_string[string_index];
        index_2 = FindIndexOfTerminal(string_letter);
        if(table[stack_number][index_2].action == '\0'){
            printf("NO , String %s can NOT be Parsed\n\n", my_string);
            printf("\n\n");
            printf(": in stack means 10 || ; in stack means 11\n");
            exit(0);
        }
        if(table[stack_number][index_2].action == 'a'){
            printf("%s --- %s Acepting :: \n", stack, input_string);
            printf("YES , String %s can be parsed\n\n", my_string);
            printf("\n\n");
            printf(": in stack means 10 || ; in stack means 11\n");
            exit(0);
        }
        if(table[stack_number][index_2].action == 's'){
            // shift
            printf("%s --- %s Shifting :: ", stack, input_string);
            stack[++stack_index] = input_string[string_index];
            for(int i=0 ; i<length_of_input_string-1 ; i++){
                input_string[i] = input_string[i+1]; 
            }
            input_string[--length_of_input_string] = '\0';
            string_letter = input_string[string_index];            
            stack[++stack_index] = table[stack_number][index_2].number + '0';
            printf("%s --- %s Shifted\n", stack, input_string);
            continue;
        } else {
            // reduce
            printf("%s --- %s reducing :: ", stack , input_string);
            for(int i=0 ; i<2*production_list[table[stack_number][index_2].number-1].length_of_rhs ; i++){
                stack[stack_index--] = '\0';
            }
            stack[++stack_index] = production_list[table[stack_number][index_2].number-1].lhs;
            index_2 = FindIndexOf(stack[stack_index]);
            stack_index++;
            index_3 = stack[stack_index-2] - '0';
            stack[stack_index] = table[index_3][index_2+number_of_terminals_used].number + '0';
            stack_number = stack[stack_index] - '0';
            printf("%s --- %s Reduced\n", stack , input_string);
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

void AddProduction(char t_lhs , char t_rhs[]){
    production_list[N].lhs = t_lhs;
    int m = 0;
    while(t_rhs[m] != '\0'){
        production_list[N].rhs[m] = t_rhs[m];
        m++;
    }
    production_list[N++].length_of_rhs = m;
    return;
}

bool IsProductionEqual(production* prod_1 , char test_l , char test_r[]){
    if(prod_1->lhs != test_l){
        return false;
    }      
    if(strcmp(prod_1->rhs,test_r) != 0){
        return false;
    }
    return true;  
}

void PrintState(states* stat){
    printf("%d :: (%d,%c)\n",stat->current_state_number , stat->number_lhs, stat->letter_rhs);
    for(int i=0 ; i<stat->number_of_productions_in_this_state ; i++){
        PrintProduction(&stat->list[i]);
    }
    return;
}

bool IsStateExist(states* stat){
    bool eq = true;
    
    for(int i=0 ; i<number_of_states ; i++){
        if(stat->number_of_productions_in_this_state == list_of_states[i].number_of_productions_in_this_state){
            for(int j=0 ; j<stat->number_of_productions_in_this_state ; j++){
                eq = IsProductionEqual(&list_of_states[i].list[j],stat->list[j].lhs,stat->list[j].rhs);
                if(eq == false){                    
                    break;
                }
            }
            if(eq == false){
                eq = true;
                continue;
            } else{
                return true;
            }
        } else{
            continue;
        }        
    }
    return false;
}     

void ResetState(states* stat){
    for(int i=0 ; i<stat->number_of_productions_in_this_state ; i++){
        stat->list[i] = temp;
    }
    stat->number_of_productions_in_this_state = 0;
    return;
}

int FindShiftState(char test , production* prod){
    production test_prod = *prod;
    for(int i=0 ; i<test_prod.length_of_rhs ; i++){
        if(test_prod.rhs[i] == '.'){
            test_prod.rhs[i] = test_prod.rhs[i+1];
            test_prod.rhs[i+1] = '.';
            break;
        }
    }
    for(int i=0 ; i<number_of_states ; i++){
        if((test == list_of_states[i].letter_rhs) && (IsProductionEqual(&test_prod,list_of_states[i].list[0].lhs,list_of_states[i].list[0].rhs) == true)){
            return i;
        }
    }
    return -1;
}

void PrintBox(box* bo){
    if(bo->action == 'a'){
        printf("Accept\n");
        return;
    }
    printf("%c%d\n", bo->action , bo->number);
    return;
}

int FindProductionNumber(char lhs , char rhs[MAX]){

    bool found = true;
    
    for(int i=0 ; i<N-1 ; i++){
        if(production_list[i].length_of_rhs != strlen(rhs)){
            continue;
        }
        if(production_list[i].lhs != lhs){
            continue;
        }
        for(int j=0 ; j<production_list[i].length_of_rhs ; j++){
            if(rhs[j] != production_list[i].rhs[j]){
                found = false;
                break;
            }
        }
        if(found == false){
            continue;
        }
        return i;
    }
    
    return -1;
}

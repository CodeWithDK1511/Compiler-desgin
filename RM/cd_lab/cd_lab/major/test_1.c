#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define MAX 128
#define MAX_PRODUCTION_LENGTH 10
#define MAX_PRODUCTIONS 30

typedef struct production{
    char lhs;
    char rhs[MAX_PRODUCTION_LENGTH];
    int length_of_rhs;
} production;

char letters[26] = {'A','B','C','D','E','F','G','H','I','J','K','L','M','N','O','P','Q','R','S','T','U','V','W','X','Y','Z'};
char letters_used[26];
int number_of_non_terminals_used = 0;

char terminals_used[MAX];
int number_of_terminals_used = 0;

production production_list[MAX_PRODUCTIONS];
int N = 0;

bool TakeInputOfProductionsFromFile(char name[]);
void PrintProduction(production *prod);
void PrintAllProductions();

char CheckIfNonTerminal(char test);

void FindNumberOfNonTerminalsUsed();
void FindNumberOfTerminalsUsed();

int FindIndexOfNonTerminal(char test);
int FindIndexOfTerminal(char test);

char FIRST[MAX][MAX];
char FOLLOW[MAX][MAX];

void InitializeFIRSTandFOLLOw();

void FindFirst();
void FindFollow();

void PrintFirst();
void PrintFollow();

int main(void)

{
    //printf("Enter file name : ");
    //char inputFile[MAX];
    //scanf("%s", inputFile);
    
    char inputFile[MAX] = "text_1.txt";
    
    bool InputTaken = TakeInputOfProductionsFromFile(inputFile);
    if(InputTaken == false){
        exit(1);
    }
    
    PrintAllProductions();
    printf("\n");
    FindNumberOfNonTerminalsUsed();
    FindNumberOfTerminalsUsed();
    
    InitializeFIRSTandFOLLOw();
    
    FindFirst();
    PrintFirst();
    
    FindFollow();
    PrintFollow();
}

bool TakeInputOfProductionsFromFile(char name[]){
    FILE *fptr = NULL;
    
    fptr = fopen(name,"r");
    
    if(fptr == NULL){
        printf("File does NOT exist\n");
        return false;
    }
    
    char c = fgetc(fptr);
    production_list[N].lhs = c;
    
    
    while(c != EOF){
        production_list[N].lhs = c;
        while(((c = fgetc(fptr)) == ' ') || ((c = fgetc(fptr)) == '-') || ((c = fgetc(fptr)) == '>'));
        c = fgetc(fptr);
        while((c != '\n') && (c != EOF)){
            production_list[N].rhs[production_list[N].length_of_rhs++] = c;
            c = fgetc(fptr);
        }
        N++;
        c = fgetc(fptr);
    }
    
    
    fclose(fptr);
    
    return true;
}

void PrintProduction(production *prod){
    printf("[%d] || %c -> %s\n", prod->length_of_rhs , prod->lhs , prod->rhs);
    return;
}

void PrintAllProductions(){
    for(int i=0 ; i<N ; i++){
        PrintProduction(&production_list[i]);
    }
    return;
}

char CheckIfNonTerminal(char test){
    for(int i=0 ; i<26 ; i++){
        if(test == letters[i]){
            return test;
        }
    }
    return 1;
}

void FindNumberOfNonTerminalsUsed(){
    bool non_terminal_exist = false;
    
    for(int i=0 ; i<N ; i++){
        non_terminal_exist = false;
        for(int j=i-1 ; j>=0 ; j--){
            if(production_list[j].lhs == production_list[i].lhs){
                non_terminal_exist = true;
                break;
            }
        }
        if(non_terminal_exist == true){
            continue;
        }
        letters_used[number_of_non_terminals_used++] = production_list[i].lhs;
    }
    return;
}

void FindNumberOfTerminalsUsed(){
    bool terminal_exist = false;
    
    char check;
    
    for(int i=0 ; i<N ; i++){
        for(int j=0 ; j<production_list[i].length_of_rhs ; j++){
            check = CheckIfNonTerminal(production_list[i].rhs[j]);
            if(check != 1){
                continue;
            }
            terminal_exist = false;
            for(int k=0 ; k<number_of_terminals_used ; k++){
                if(production_list[i].rhs[j] == terminals_used[k]){
                    terminal_exist = true;
                    break;
                }
            }
            if(terminal_exist == true){
                continue;
            }
            terminals_used[number_of_terminals_used++] = production_list[i].rhs[j];
        }
    }
    
    return;
}

int FindIndexOfNonTerminal(char test){
    for(int i=0 ; i<number_of_non_terminals_used ; i++){
        if(test == letters_used[i]){
            return i;
        }
    }
    
    return -1;
}

int FindIndexOfTerminal(char test){
    for(int i=0 ; i<number_of_terminals_used ; i++){
        if(test == terminals_used[i]){
            return i;
        }
    }
    
    return -1;
}

void InitializeFIRSTandFOLLOw(){
    for(int i=0 ; i<MAX ; i++){
        for(int j=0 ; j<MAX ; j++){
            FIRST[i][j] = '\0';
            FOLLOW[i][j] = '\0';
        }
    }
    return;
}

void FindFirst(){
    bool changed = false;
    bool terminal_exist_in_first = false;
    bool epsilon_exist = false;
    
    int index;
    int index_2;
    
    char check;
    
    int num;
    int num_2;
    int place_terminal_here;
    
    int next = 0;
    
    again : changed = false;
    for(int i=0 ; i<N ; i++){
        index = FindIndexOfNonTerminal(production_list[i].lhs);
        check = CheckIfNonTerminal(production_list[i].rhs[0]);
        if(check == 1){
            num = 0;
            terminal_exist_in_first = false;
            while(FIRST[index][num] != '\0'){
                if(FIRST[index][num] == production_list[i].rhs[0]){
                    terminal_exist_in_first = true;
                    break;
                }
                num++;
            }
            if(terminal_exist_in_first == true){
                continue;
            }
            FIRST[index][num++] = production_list[i].rhs[0];
            FIRST[index][num] = '\0';
            changed = true;
            continue;
        }
        next = 0;
exist : index_2 = FindIndexOfNonTerminal(production_list[i].rhs[next]);
        place_terminal_here = 0;
        while(FIRST[index][place_terminal_here] != '\0'){
            place_terminal_here++;
        }
        num = 0;
        epsilon_exist = false;
        while(FIRST[index_2][num] != '\0'){
            if(FIRST[index_2][num] == '#'){
                epsilon_exist = true;
                num++;
                continue;
            }
            terminal_exist_in_first = false;
            num_2 = 0;
            while(FIRST[index][num_2] != '\0'){
                if(FIRST[index][num_2] == FIRST[index_2][num]){
                    terminal_exist_in_first = true;
                    break;
                }
                num_2++;
            }
            if(terminal_exist_in_first == false){
                FIRST[index][place_terminal_here++] = FIRST[index_2][num];
                FIRST[index][place_terminal_here] = '\0';
                changed = true;
            }
            num++;
        }
        if(epsilon_exist == true){
            next++;
            goto exist;
        }
    }
    if(changed == true){
        goto again;
    }
    return;
}

void PrintFirst(){
    int num = 0;
    for(int i=0 ; i<number_of_non_terminals_used ; i++){
        printf("FIRST{%c} = {", letters_used[i]);
        num = 0;
        while(FIRST[i][num] != '\0'){
            if(FIRST[i][num+1] != '\0'){
                printf("%c,", FIRST[i][num]);
            } else{
                printf("%c}\n", FIRST[i][num]);
            }
            num++;
        }
    }
    printf("\n\n");
    return;
}

void FindFollow(){
    FOLLOW[0][0] = '$';
    FOLLOW[0][1] = '\0';
    
    bool terminal_exist_in_follow = false;
    bool changed = false;
    bool epsilon_exist = false;
    
    char check;
    
    int index;
    int index_2;
    
    int num = 0;
    int num_2 = 0;
    int place_terminal_here = 0;
    
    for(int i=0 ; i<N ; i++){
        for(int j=1 ; j<production_list[i].length_of_rhs ; j++){
            if(production_list[i].rhs[0] == '#'){
                break;
            }
            check = CheckIfNonTerminal(production_list[i].rhs[j]);
            if(check == 1){
                check = CheckIfNonTerminal(production_list[i].rhs[j-1]);
                if(check == 1){
                    continue;
                }
                index = FindIndexOfNonTerminal(production_list[i].rhs[j-1]);
                num = 0;
                terminal_exist_in_follow = false;
                while(FOLLOW[index][num] != '\0'){
                    if(FOLLOW[index][num] == production_list[i].rhs[j]){
                        terminal_exist_in_follow = true;
                        break;
                    }
                    num++;
                }
                if(terminal_exist_in_follow == true){
                    continue;
                }
                FOLLOW[index][num++] = production_list[i].rhs[j];
                FOLLOW[index][num] = '\0';
                continue;
            }
        }
    }
    
    int next = 0;
    int prev = 0;
    
    changed_follow : changed = false;
    
    for(int i=0 ; i<N ; i++){
        for(int j=0 ; j<production_list[i].length_of_rhs ; j++){
            check = CheckIfNonTerminal(production_list[i].rhs[j]);
            if(check != 1){
                if(production_list[i].rhs[j+1] == '\0'){
                    index = FindIndexOfNonTerminal(production_list[i].lhs);
                    prev = 0;
         ep_exist : epsilon_exist = false;
                    if(j-prev == -1){
                        continue;
                    }
                    index_2 = FindIndexOfNonTerminal(production_list[i].rhs[j-prev]);
                    place_terminal_here = 0;
                    while(FOLLOW[index_2][place_terminal_here] != '\0'){
                        place_terminal_here++;
                    }
                    num = 0;
                    while(FOLLOW[index][num] != '\0'){
                        terminal_exist_in_follow = false;
                        num_2 = 0;
                        while(FOLLOW[index_2][num_2] != '\0'){
                            if(FOLLOW[index_2][num_2] == FOLLOW[index][num]){
                                terminal_exist_in_follow = true;
                                break;
                            }
                            num_2++;
                        }
                        if(terminal_exist_in_follow == false){
                            FOLLOW[index_2][place_terminal_here++] = FOLLOW[index][num];
                            FOLLOW[index_2][place_terminal_here] = '\0';
                            changed = true;
                        }
                        num++;
                    }
                    num_2 = 0;
                    while(FIRST[index_2][num_2] != '\0'){
                        if(FIRST[index_2][num_2] == '#'){
                            epsilon_exist = true;
                            break;
                        }
                        num_2++;
                    }
                    if(epsilon_exist == true){
                        prev++;
                        goto ep_exist;
                    }
                } else{
                    next = 1;
     exist_follow : check = CheckIfNonTerminal(production_list[i].rhs[j+next]);
                    if(check != 1){
                        epsilon_exist = false;
                        place_terminal_here = 0;
                        index = FindIndexOfNonTerminal(production_list[i].rhs[j]);
                        while(FOLLOW[index][place_terminal_here] != '\0'){
                            place_terminal_here++;
                        }
                        num = 0;
                        index_2 = FindIndexOfNonTerminal(production_list[i].rhs[j+next]);
                        while(FIRST[index_2][num] != '\0'){
                            if(FIRST[index_2][num] == '#'){
                                epsilon_exist = true;
                                num++;
                                continue;
                            }
                            terminal_exist_in_follow = false;
                            num_2 = 0;
                            while(FOLLOW[index][num_2] != '\0'){
                                if(FOLLOW[index][num_2] == FIRST[index_2][num]){
                                    terminal_exist_in_follow = true;
                                    break;
                                }
                                num_2++;
                            }
                            if(terminal_exist_in_follow == false){
                                FOLLOW[index][place_terminal_here++] = FIRST[index_2][num];
                                FOLLOW[index][place_terminal_here] = '\0';
                                changed = true;
                            }
                            num++;
                        }
                        if(epsilon_exist == true){
                            next++;
                            goto exist_follow;
                        }
                    }
                }
            }
        }
    }
    if(changed == true){
        goto changed_follow;
    }
}

void PrintFollow(){
    int num = 0;
    for(int i=0 ; i<number_of_non_terminals_used ; i++){
        printf("FOLLOW{%c} = {", letters_used[i]);
        num = 0;
        while(FOLLOW[i][num] != '\0'){
            if(FOLLOW[i][num+1] != '\0'){
                printf("%c,", FOLLOW[i][num]);
            } else{
                printf("%c}\n", FOLLOW[i][num]);
            }
            num++;
        }
    }
    return;
}

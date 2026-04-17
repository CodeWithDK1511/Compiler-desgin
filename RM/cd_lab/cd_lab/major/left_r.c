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

int letter_to_be_used = 25;

production production_list[MAX_PRODUCTIONS];
int N = 0;
int recursion_status[MAX_PRODUCTIONS] = {0};

bool TakeInputOfProductionsFromFile(char name[]);
void PrintProduction(production *prod);
void PrintAllProductions();

void RemoveLeftRecursion();

void AddProduction(char lhs , char rhs[]);
void RemoveProductionAtIndex(int index);

int main(void)

{
    char inputFile[MAX] = "text_2.txt";
    
    bool InputTaken = TakeInputOfProductionsFromFile(inputFile);
    if(InputTaken == false){
        exit(1);
    }
    
    PrintAllProductions();
    printf("\n");
    
    RemoveLeftRecursion();
    
    PrintAllProductions();
    printf("\n");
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
        if(recursion_status[i] == -1){
            continue;
        }
        PrintProduction(&production_list[i]);
    }
    return;
}

void RemoveLeftRecursion(){
    char test_word[MAX];
    int l;

    
    for(int i=0 ; i<N ; i++){
        if((production_list[i].lhs == production_list[i].rhs[0]) && (recursion_status[i] == 0)){
            for(int j=0 ; j<N ; j++){
                if((production_list[j].lhs == production_list[i].lhs) && (recursion_status[j] == 0)){
                    if(production_list[j].rhs[0] != production_list[i].lhs){
                        strcpy(test_word,production_list[j].rhs);
                        l = 0;
                        l = strlen(test_word);
                        test_word[l++] = letters[letter_to_be_used];
                        test_word[l] = '\0';
                        letter_to_be_used--;
                        AddProduction(production_list[j].lhs,test_word);
                        //RemoveProductionAtIndex(j);
                        recursion_status[j] = -1;
                        recursion_status[N] = 1;
                    } else {
                        strcpy(test_word,
                    }
                    
                }
            }
        }
    }
}

void AddProduction(char lhs , char rhs[]){
    production_list[N].lhs = lhs;
    strcpy(production_list[N].rhs,rhs);
    production_list[N].length_of_rhs = strlen(production_list[N].rhs);
    N++;
    printf("added %c -> %s\n",production_list[N-1].lhs , production_list[N-1].rhs );
    return;
}

void RemoveProductionAtIndex(int index){
    for(int i=index ; i<N ; i++){
        production_list[i] = production_list[i+1];
    }
    production_list[N].lhs = '\0';
    for(int i=0 ; i<MAX_PRODUCTION_LENGTH ; i++){
        production_list[N].rhs[i] = '\0';
    }
    production_list[N].length_of_rhs = 0;
    N--;
    return;
}

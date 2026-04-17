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

production production_list[MAX_PRODUCTIONS];
int N = 0;

void TakeInputOfProductions(production* prod);
void PrintProduction(production* prod);
void AddProduction(char LHS , char RHS[]);
void AddNullProduction(char LHS);

char CheckIfNonTerminal(char test_character);
int FindIndexOf(char test_character);

int recursion_status[MAX_PRODUCTIONS];

char letters[26] = {'A','B','C','D','E','F','G','H','I','J','K','L','M','N','O','P','Q','R','S','T','U','V','W','X','Y','Z'};
int letter_to_be_used = 26;

char letters_used[26];
int code_numbers[26] = {-1};
int number_of_letters_used = 0;

bool non_terminal_available = false;

int main(void)

{
    printf("How many productions do you want to give : ");
    scanf("%d", &N);
    getchar();

    char word[MAX];
    char word_2[MAX];

    int l_1;
    int l_2;
    
    char c;

    // Taking input of the production
    for(int i=0 ; i<N ; i++){
	TakeInputOfProductions(&production_list[i]);
	recursion_status[i] = 0;
    }
    
    //Removing Indirect Recursion
    
    //assigning code numbers to non-terminals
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
    
    //dealing with indirect recursion
    for(int i=0 ; i<N ; i++){
        c = CheckIfNonTerminal(production_list[i].rhs[0]);
        if((c == production_list[i].lhs) || (c == 1)){
            //printf("check\n");
            continue;
        } else{
            if(FindIndexOf(production_list[i].lhs) < FindIndexOf(c)){
                continue;
            } else{
                recursion_status[i] = -3;
                strcpy(word_2,production_list[i].rhs);
                l_2 = strlen(word_2);
                for(int j=0 ; j<l_2 ; j++){
		    word_2[j] = word_2[j+1];
		}
	        l_2--;
	        word_2[l_2++] = '\0';
	        for(int j=0 ; j<N ; j++){
	            if(production_list[j].lhs == c){
	                strcpy(word,production_list[j].rhs);
	                l_1 = strlen(word);
	                for(int k=0 ; k<l_2 ; k++){
	                    word[l_1++] = word_2[k];
	                }
	                word[l_1] = '\0';
	                printf("%s\n", word);
	                AddProduction(production_list[i].lhs,word);
	                word[0] = '\0';
	                l_1 = 0;
	            }
	        }
	        word_2[0] = '\0';
	        l_2 = 0;
            }
        }
    }
    

    // Removing Direct Recursion
   /* for(int i=0 ; i<N ; i++){
	if((production_list[i].rhs[0] == production_list[i].lhs) && (recursion_status[i] == 0)){
            letter_to_be_used--;
	    recursion_status[i] = 1;
	    for(int j=0 ; j<N ; j++){
		if((production_list[j].lhs == production_list[i].lhs) && (recursion_status[j] == 0)){
		    if(production_list[j].rhs[0] == production_list[j].lhs){
			recursion_status[j] = 1;
    		    } else {
			recursion_status[j] = 2;
		    }
		} 
	    }
	    for(int j=0 ; j<N ; j++){
		if(recursion_status[j] == 2){		   
		    word[0] = '\0';
		    strcpy(word,production_list[j].rhs);
		    l_1 = strlen(word);
		    word[l_1] = letters[letter_to_be_used];
		    word[l_1+1] = '\0';
		    AddProduction(letters[letter_to_be_used],word);
		    recursion_status[j] = -1;
		    word[0] = '\0';
		    l_1 = 0;		    
		} else if(recursion_status[j] == 1){
		    word_2[0] = '\0';
		    strcpy(word_2,production_list[j].rhs);
		    l_2 = strlen(word_2);
		    for(int k=0 ; k<l_2 ; k++){
			word_2[k] = word_2[k+1];
		    }
		    l_2--;
		    word_2[l_2++] = letters[letter_to_be_used];
		    word_2[l_2] = '\0';
		    AddProduction(production_list[i].lhs,word_2);
		    recursion_status[j] = -1;
		    word_2[0] = '\0';
		    l_2 = 0;
		}
            }
	    AddNullProduction(letters[letter_to_be_used]);
	}
    }
*/
    printf("\n\n");

    for(int i=0 ; i<N ; i++){
	if(recursion_status[i] == 0){
        	PrintProduction(&production_list[i]);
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

void AddProduction(char LHS , char RHS[]){
    production_list[N].lhs = LHS;
    strcpy(production_list[N].rhs,RHS);
    production_list[N].length_of_rhs = strlen(production_list[N].rhs);
    recursion_status[N] = 0;
    N++;
    return;
}

void AddNullProduction(char LHS){
    production_list[N].lhs = LHS;
    production_list[N].rhs[0] = '$';
    production_list[N].rhs[1] = '\0';
    production_list[N].length_of_rhs = 1;
    recursion_status[N] = 0;
    N++;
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

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX 128

char list_of_keywords[MAX][MAX] = {"int", "char" , "long" , "float" , "double" , "bool"};
int total_keywords = 6;

int main(void)

{
    char word[MAX];
    char output_word[MAX];
    
    FILE *fptr1;
    
    char name[MAX];
    printf("Enter the name of the word : ");
    scanf("%s", name);

    fptr1 = fopen(name,"r");

    int i = 0;

    char c;
    c = fgetc(fptr1);

    while(c != EOF){        
        again : while(c != ' '){
            word[i] = c;
       	    word[i+1] = '\0';
	    i++;
//	    printf("check-1 ---> -%c-\n", c);
	    c = fgetc(fptr1);	

        }
        word[i] = '\0';
        i = 0;
        if((strcmp(word,"int") == 0) || (strcmp(word,"char") == 0) || (strcmp(word,"float") == 0) || (strcmp(word,"double") == 0)){
	    c = fgetc(fptr1);
            while((c != ' ') && (c != ';')){
	        output_word[i] = c;
	        output_word[i+1] = '\0';
		i++;
//		printf("check-2 ---> -%c-\n", c);
		c = fgetc(fptr1);
            }
            output_word[i] = '\0';
	    printf("%s \n", output_word);
            i = 0;
	    c = fgetc(fptr1);
	    goto again;
        } else{
	    i = 0;
	    word[i] = '\0';
	    if(c == EOF){
		exit(1);
	    }
            c = fgetc(fptr1);
	    
	    
	    goto again;
        }

    }
    

    fclose(fptr1);
}

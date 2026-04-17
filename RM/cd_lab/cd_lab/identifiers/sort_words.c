#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX 128

char list_of_keywords[][MAX] = {"int" , "char" , "long" , "short" , "void" , "FILE" , "bool"};
int number_of_keywords = 7;

char output_words[MAX][MAX];
int n = 0;

int main(void)

{
    FILE *fptr1 = NULL;
    FILE *fptr2 = NULL;
    FILE *fptr3 = NULL;
    
    FILE *output = NULL;
    output = fopen("output.txt","w");
        
    printf("Enter Name of the file : ");
    char file_name[MAX];
    scanf("%s", file_name);
    
    fptr1 = fopen(file_name,"r");
    if(fptr1 == NULL){
        printf("File does NOT exist\n");
        exit(1);
    }
    
    char c;
    char d;
    
    int b = 0;
    
    int k = 0;
    
    bool isFunction = false;
    
    char test_word[MAX];
    int index = 0;
    
    c = fgetc(fptr1);
    
    while(c != EOF){
        start : while(c == ' '){
            c = fgetc(fptr1);
        }      
        again : while((c != ' ') && (c != EOF) &&(c != '\n')){
            if(c == '"'){
                while((c = fgetc(fptr1)) != '"'){
                    if(c == EOF){
                        exit(1);
                    }
                }
                c = fgetc(fptr1);
                goto again;
            } else if(c == '('){                
                b++;
                
   find_again : while((c = getc(fptr1)) != ')'){
                    if(c == '\''){
                        while((c = fgetc(fptr1)) != '\'');
                    }
                    if(c == '"'){
                        while((c = fgetc(fptr1)) != '"');
                    }
                    if(c == '('){
                        b++;
                        goto find_again;
                    }
                }
                if(b == 1){
                    while(k != index){
                        fputc(test_word[k],output);
                        k++;
                    }
                    fputc('\n',output);
                    k = 0;
                    index = 0;
                    test_word[0] = '\0';
                    b--;
                    goto start;
                } else{
                    b--;
                    goto find_again;
                }              
                                
            }            
            
            test_word[index++] = c;
            test_word[index] = '\0';
            c = fgetc(fptr1);
        }
        fptr3 = fptr1;
        d = c;
        if((c = fgetc(fptr1)) == EOF){
            break;
        } 
        
        fptr1 = fptr3;
        
        
        
        
        for(int p=0 ; p<number_of_keywords ; p++){            
            if((strcmp(test_word,list_of_keywords[p])) == 0){
                fptr2 = fptr1;
                d = c;
         find : while(d != ';'){
                    while(d == ' ' ){
                        d = fgetc(fptr2);
                    }
                    
                    while((d != ' ') && (d != '[') && (d != '(') && (d != ',') && (d != ';') && (d != ')') && (d != '=')){
                        fputc(d,output);
                        d = fgetc(fptr2);
                    }
                    fputc('\n',output);
                    if((d == ';') || (d == ')')){
                        isFunction = false;
                        goto compl;
                    } else if((d == '[') || (d == ' ')){
                        d = fgetc(fptr2);
                        while((d != ',') && (d != '=')){
                            if(d == ';'){
                            goto compl;
                            }
                            d = fgetc(fptr2);
                        }
               equals : if(d == '='){
                            d = fgetc(fptr2);
                    comma : while((d != ',') && (d != '{')){
                                if(d == ';'){
                                    goto compl;
                                }
                                d = fgetc(fptr2);
                            }
                            if(d == '{'){
                                while((d = fgetc(fptr2)) != '}');
                                goto comma;
                            }
                        }
                        while((d = fgetc(fptr2)) == ' '){
                        }
                        if(isFunction == true){
                            c = d;
                            fptr1 = fptr2;
                            test_word[0] = '\0';
                            index = 0;
                            goto again;
                        }
                        goto find;
                    } else if(d == '('){
                        isFunction = true;
                        d = fgetc(fptr2);
                        c = d;
                        fptr1 = fptr2;  
                        test_word[0] = '\0';
                        index = 0;
                        goto start;
                    } else if(d == '='){
                        goto equals;
                    }
                    d = fgetc(fptr2);
                }                            
            }
        }
                    
compl : index = 0;
        test_word[0] = '\0';
        isFunction = false;
        goto start;
    }    
    fclose(output);
    
    // Removing Dublicates
    FILE *fptr4 = NULL;
    
    fptr4 = fopen("output.txt","r");
    
    char cp;
    
    bool exist = false;    
    
    int m = 0;
    char testing_word[MAX];      
    
     while((cp = fgetc(fptr4)) != EOF){
        m = 0;
        testing_word[0] = '\0';
        exist = false;
        while((cp != '\n') && (cp != EOF)){
            testing_word[m++] = cp;  
            testing_word[m] = '\0';
            cp = fgetc(fptr4);
        }
        
        for(int i=n ; i>0 ; i--){            
            if((strcmp(testing_word,output_words[i])) == 0){
                exist = true;
                break;
            }
        }
        if(exist == false){        
            strcpy(output_words[n],testing_word);
            n++;
        }
        
    }
    
    fclose(fptr4);
    
    
    // sorting the words      
    char temp[MAX];
    
    for(int i=0 ; i<(n-1) ; i++){
        for(int j=i+1 ; j<n ; j++){
            if(strcmp(output_words[i],output_words[j]) > 0){
                strcpy(temp,output_words[i]);
                strcpy(output_words[i],output_words[j]);
                strcpy(output_words[j],temp);
            }
        }
    }
    
    //final output
    for(int i=0 ; i<n ; i++){
        printf("%s\n", output_words[i]);
    }
    
}

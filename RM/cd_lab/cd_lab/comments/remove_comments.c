#include <stdio.h>
#include <stdlib.h>

#define MAX 128

int main(void)

{
    FILE *fptr1 = NULL;
    FILE *fptr2 = NULL;
    FILE *fptr3 = NULL;
    
    fptr3 = fopen("output.c","w");
    
    printf("Enter Name of the file : ");
    char file_name[MAX];
    scanf("%s", file_name);
    
    fptr1 = fopen(file_name,"r");
    if(fptr1 == NULL){
        printf("File does NOT exist\n");
        exit(1);
    }
    
    char c;
    
    while((c = fgetc(fptr1)) != EOF){
        first : if(c == '"'){
            fputc(c,fptr3);
            while((c = fgetc(fptr1)) != '"'){
                fputc(c,fptr3);
                if(c == EOF){
                    exit(2);
                }
            }
            fputc(c,fptr3);
        } else if(c == '/'){
            c = fgetc(fptr1);
            if(c == '/'){
                while((c = fgetc(fptr1)) != '\n');
            } else if(c == '*'){
            find_star : while((c = fgetc(fptr1)) != '*'){
                        if(c == EOF){
                           exit(3);
                        }
                    }
                if((c = fgetc(fptr1)) != '/'){
                    goto find_star;
                }
            } else{                
                fputc('/',fptr3);
                fputc(c,fptr3);
                c = fgetc(fptr1);
                goto first;  
            }
        } else{
            fputc(c,fptr3);
        } 
    }
    // printf("%c", c);
    
    
    
    fclose(fptr1);
}

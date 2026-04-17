#include <stdio.h>
#include <stdlib.h>

int main(){

    FILE* fptr;
    FILE* fptr2;
    
    fptr=fopen("1.c", "r");
    fptr2 = fopen("w.txt", "w");

    char c[10000];
    if (fptr!=NULL)
    {
       while(fgets(c,1000,fptr)){
        printf("%s", c);

      }

      fputs("this is a comment removal programing\n",fptr2);
      fputs("this is and mannifestation to score 15/15 tommorow let it happen",fptr2);

    }
    else
    {
        printf("File not found\n");
    }

    fclose(fptr);
    fclose(fptr2);
    return 0;

}
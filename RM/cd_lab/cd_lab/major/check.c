#include <stdio.h>
#include <stdlib.h>

int main(void)

{
    int num = 0;
    
    int list[5] = {3,4,5,6,7};
    
    while(list[++num] != 7){
        printf("%d\n", list[num]);
    }
    
}

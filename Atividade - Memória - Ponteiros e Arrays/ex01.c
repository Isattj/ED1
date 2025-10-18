#include <stdio.h>

int main(){
    int i = 30;
    int* x = &i;

    int v[4] = {1, 2, 3, 4};
    int* p;
    p = v;

    int* w;
    w = v + 2;

    for(int i = 0; i < 4; i++){
        printf("%d \n", *(p + i));
    }
}
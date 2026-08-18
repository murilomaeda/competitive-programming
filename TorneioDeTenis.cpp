#include <bits/stdc++.h>
using namespace std;

int main()
{
    char resultado;
    int i, vitoria=0;

    for(i=0 ; i<6 ; i++){
        scanf(" %c", &resultado);
        if (resultado=='V'){
            vitoria++;
        }
    }
    cerr << vitoria << "\n";

    if(vitoria== 5 || vitoria == 6){
        printf("1");
    } else if (vitoria== 4 || vitoria == 3){
        printf("2");
    } else if (vitoria== 2 || vitoria == 1){
        printf("3");
    } else {
        printf("-1");
    }

}

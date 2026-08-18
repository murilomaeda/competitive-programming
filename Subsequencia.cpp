#include <bits/stdc++.h>
using namespace std;

int main()
{
	int a, b, seqa[100001], seqb[100001], i, j;
    scanf("%d%d", &a, &b);

    for(i=0 ; i<a ; i++){
        scanf("%d", &seqa[i]);
    } 
    
    for(i=0 ; i<b ; i++){
        scanf("%d", &seqb[i]);
    }

    int posa= -1;
    for(i=0 ; i<b ; i++){
        bool entrou=false;
        for(j=posa+1 ; j<a ; j++){
            if(seqb[i]== seqa[j]){
                entrou=true;
                posa=j;
                break;
            }
        }
        
        if(entrou==false){
        printf("N");
        return 0;
    }
        
    }

    printf("S");

    
}

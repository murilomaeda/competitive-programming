#include <bits/stdc++.h>
using namespace std;
int k,n;
long long m;
int main(){

    cin >> n >> k;

    vector<long long>a(n);
    vector<long long>b(n);
    

    for(int i = 0; i < n; i++) cin >> a[i];

    for(int i = 0; i < n; i++) cin >> b[i];

    long long soma2 = 0;
    long long soma = 0;
    for(int i = 0; i < n; i++){
         soma2 +=max(a[i],b[i]);
    } 

    if(k==0){
        for(int i = 0; i < n; i++){
            soma+=max(a[i],b[i]*2);
        }

        if(soma2>=soma){
            cout << soma2;
            return 0;
        }
        else{
            cout << soma;
            return 0;
        }
    }

    long long sufixo = 0;
    for(int i = k; i < n; i++){
        sufixo += max(a[i], b[i]*2);
    }
    
    set<pair<long long, int>> dif;

    long long sb = 0;
    long long sa = 0;

    for(int i = 0; i < k-1; i++){

        dif.insert({a[i]-b[i],i});
        sb += b[i];

    }


    for(int i = k-1; i < n; i++){
        soma = 0;
        soma += sufixo;
        soma += b[i];

        soma+=sa;
        soma+=sb;

        dif.insert({a[i]-b[i],i});
        sb+=b[i];

        pair<int,int> maior = *(--dif.end());
        dif.erase(--dif.end());
        sb-=b[maior.second];
        sa+=a[maior.second];

        sufixo-=max(a[i], b[i]*2);
        m = max(m,soma);

    }


        if(soma2 >= m){
            cout << soma2;
        }
        else{
            cout << m;
        }
    
}



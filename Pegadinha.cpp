#include<bits/stdc++.h>
using namespace std;

int calc(int v)
{
    int cont = 1;
    for(int i = 2; i <= v; i++) {if((v%i == 0)){cont++;}}
    return cont;
}

void solve()
{
    int n; cin >> n;
    for(int i = 1; i <= n; i++) if(calc(i)%2 == 1) {cerr << i << "\n";}
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    //while(1) solve();
    int n; cin >> n;
    for(int i = 1; i <= n; i++)
    {
        double aux = (int) sqrt((double) i);
        double bonga = sqrt((double) i);
        if(bonga - aux == 0.0) cout << i << "\n";
    }

}

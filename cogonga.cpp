#include <bits/stdc++.h>
using namespace std;

int l, c, p;
int pl[10], pc[10];
int tab[10][10];

int bl[10], bc[10];
int aux = 1;
int resp = 0;

void solve(int id, int num)
{
    if(id > aux) {resp = max(resp, num); return;}
    if (tab[bl[id]][bc[id]] == 0) {
        if (tab[bl[id]-1][bc[id]] != 2 && tab[bl[id]+1][bc[id]] != 2 && tab[bl[id]][bc[id]-1] != 2 && tab[bl[id]][bc[id]+1] != 2) {
            tab[bl[id]][bc[id]] = 2;
            solve(id + 1, num + 1);
            tab[bl[id]][bc[id]] = 0;
        }

        solve(id + 1, num);

    }

    // return max(resp1, resp2);
}

int main(){
    cin >> l >> c >> p;
    for(int i = 1; i <= p; i++){
        int a, b; cin >> a >> b;
        tab[a][b] = 1;
        pl[i] = a;
        pc[i] = b;
    }

    for(int i = 1; i <= p; i++){
        if(tab[pl[i]-1][pc[i]] == 0 && pl[i]-1 != 0){
            bl[aux] = pl[i]-1;
            bc[aux] = pc[i];
            aux++;
            // cout << pl[i]-1 << " " << pc[i] << endl;
        }
        if(tab[pl[i]+1][pc[i]] == 0 && pl[i]+1 != l+1){
            bl[aux] = pl[i]+1;
            bc[aux] = pc[i];
            aux++;
            // cout << pl[i]+1 << " " << pc[i] << endl;
        }
        if(tab[pl[i]][pc[i]-1] == 0 && pc[i]-1 != 0){
            bl[aux] = pl[i];
            bc[aux] = pc[i]-1;
            aux++;
            // cout << pl[i] << " " << pc[i]-1 << endl;/
        }
        if(tab[pl[i]][pc[i]+1] == 0 && pc[i]+1 != c+1){
            bl[aux] = pl[i];
            bc[aux] = pc[i]+1;
            aux++;
            // cout << pl[i] << " " << pc[i]+1 << endl;
        }
    }


    solve(1,0);
    cerr << aux << "||\n";
    cout << resp << endl;
    /*int i = 1, resp1 = 0, resp2 = 0;
    while(i <= aux)
    {
        if(tab[bl[i]][bc[i]] == 0)
        {
            if(tab[bl[i]-1][bc[i]] != 2 && tab[bl[i]+1][bc[i]] != 2 && tab[bl[i]][bc[i]-1] != 2 && tab[bl[i]][bc[i]+1] != 2){

            }
        }
    }*/

}

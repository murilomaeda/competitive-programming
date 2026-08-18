#include<bits/stdc++.h>
using namespace std;
vector<int> dir[25];

int chaves = 0, resp = 25;
void bt(int id, int rap,int d, int m)
{

    // cerr << resp << "||\n";
    if(__builtin_popcount(chaves) >= m) {resp = min(resp,rap); return;}
    if(id == d)  return;


    // cerr << id << "||\n";

    int ant = chaves;
    for(int cur : dir[id]) {chaves = chaves|(1 << cur);}
    // cerr << "\n";
    // cerr << __builtin_popcount(chaves) << " " << id << "]]\n";
    bt(id+1,rap+1,d, m);
    chaves = ant;

    bt(id+1,rap,d, m);

}

void solve()
{
    int m,d; cin >> m >> d;

    for(int i = 0; i < d; i++)
    {
        int n; cin >> n;
        dir[i].clear();
        for(int j = 0; j < n; j++)
        {
            int aux; cin >> aux;
            dir[i].push_back(aux);
        }
    }


    resp = 25; chaves = 0;

    bt(0,0,d,m);


    if(resp == 25) cout << "Desastre!\n";
    else cout << resp << "\n";
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int t; cin >> t;
    while(t--) solve();
}

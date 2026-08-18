#include<bits/stdc++.h>
using namespace std;


int dy[] = {1,-1,0,0};
int dx[] = {0,0,1,-1};


int calc(int x,int y,int n, int m)
{
    int cont = 0;
    for(int i = 0; i < 4; i++)
    {
        int atx = x + dx[i];
        int aty = y + dy[i];

        if(atx <= 0 || atx > n || aty <= 0 || aty > m) continue;
        cont ++;
    }

    return cont;
}

void solve()
{
    int n,m; cin >> n >> m;

    int x1,x2,y1,y2; cin >> x1 >> y1 >> x2 >> y2;
    int aux = min(calc(x1,y1,n,m),calc(x2,y2,n,m));
    int bonga = min(m,n);

    cout << min(aux,bonga) << "\n";

}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int t; cin >> t;
    while(t--) solve();
}

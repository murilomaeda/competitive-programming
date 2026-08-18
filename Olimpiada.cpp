#include<bits/stdc++.h>
#define ff first
#define ss second
using namespace std;

pair<int,pair<int,int>> pontos[110];
pair<int,pair<int,int>> aux[110];
bool marc[110];

bool cmp(pair<int,pair<int,int>> a, pair<int,pair<int,int>> b)
{
    if(a.ff == b.ff)
    {
        if(a.ss.ff == b.ss.ff)
            return a.ss.ss > b.ss.ss;
        return a.ss.ff > b.ss.ff;
    }

    return a.ff > b.ff;
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,m; cin >> n >> m;

    for(int i = 0; i < m; i++)
    {
        int o,p,b; cin >> o >> p >> b;
        pontos[o].ff++;
        pontos[p].ss.ff++;
        pontos[b].ss.ss++;

        aux[o].ff++;
        aux[p].ss.ff++;
        aux[b].ss.ss++;
    }

    sort(pontos + 1,pontos + (1 + n),cmp);

    for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= n; j++)
        {
            if(!marc[j])
            {
                // cerr << pontos[i].ff << " " << pontos[i].ss.ff << " " << pontos[i].ss.ss << "\n";
                if(pontos[i] == aux[j])
                {
                    cout << j << " ";
                    marc[j] = true;
                }
            }
        }
    }

}

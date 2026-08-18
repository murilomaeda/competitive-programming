#include<bits/stdc++.h>
#define ff first
#define ss second
using namespace std;
const int MAXN = 1e5 + 10;
int pai[MAXN], score[MAXN], power[MAXN];

void build(int v)
{
    pai[v] = v;
    score[v] = power[v];
}

pair<int,int> find(int v)
{
    // cerr << v << "||\n";
    if(pai[v] == v) return {v,score[v]};
    auto aux = find(pai[v]);
    pai[v] = aux.ff;
    score[v] = min(aux.ss,score[v]);
    return {pai[v],score[v]};
}

void un(int a, int b)
{
    auto ax = find(a);
    auto bx = find(b);
    pai[bx.ff] = ax.ff;
    score[b] = min(score[b],score[a]);
    // cerr << score[b] << " " << b << "\n";
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,m; cin >> n >> m;
    for(int i = 1; i <= n; i++) {cin >> power[i]; build(i);}

    while(m--)
    {
        char type; cin >> type;
        if(type == '?')
        {
            int a; cin >> a; find(a);
            cout << score[a] << "\n";
        }
        else
        {
            int a,b; cin >> a >> b;
            un(a,b);
        }
    }
}

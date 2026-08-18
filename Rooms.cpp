#include <bits/stdc++.h>
using namespace std;
// #define int long long
#define ff first
#define ss second
#define sua_mae void

const int MAXN = 1e6 + 10;

int pai[MAXN*2], sum[MAXN*2], mx[MAXN*2];
bool tem0[MAXN*2];
vector<pair<int,int>> aux;
int nodes;

int find(int v)
{
    if(pai[v] == v) return v;
    find(pai[v]);
    mx[v] = max(mx[v],mx[pai[v]]);
    return pai[v] = find(pai[v]);
}

void un(int a, int b, int cost)
{
    a = find(a);
    b = find(b);

    if(a == b) return;

    pai[b] = a;
    mx[b] = max(0,cost - sum[b]);
    sum[a] += sum[b];

    if(tem0[b])
    {
        pai[b] = b;
        tem0[a] = true;
    }

}

int32_t main(sua_mae)
{
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;

    for(int i = 1; i <= N; i++)
    {
        pai[i] = i;
        cin >> sum[i];
    }
    pai[0] = 0; pai[N+1] = N+1;
    tem0[0] = true; tem0[N+1] = true;
    nodes = N + 1;

    for(int i = 1; i <= N + 1; i++)
    {
        int ax; cin >> ax;
        aux.push_back({ax,i});
    }

    sort(aux.begin(),aux.end());

    for(auto [w , id] : aux)
    {
        nodes++;
        pai[nodes] = nodes;
        un(nodes,id-1,w);
        un(nodes,id,w);
    }

    for(int i = 1; i <= N; i++)
    {
        find(i);
        cout << mx[i] << " ";
    }


}

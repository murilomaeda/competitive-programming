#include<bits/stdc++.h>
#define ff first
#define ss second
using namespace std;
const int MAXN = 3e5 + 10;
int pai[MAXN],len[MAXN],sz[MAXN];
bool deu = true;

void build(int v)
{
    pai[v] = v;
    len[v] = 0;
    sz[v] = 1;
}

pair<int,int>find(int v)
{
    if(pai[v] == v) return {v,0};

    auto aux = find(pai[v]);
    pai[v] = aux.ff;
    len[v] = (aux.ss + len[v])%2;
    return {pai[v],len[v]};
}

void un(int a, int b)
{
    auto A = find(a);
    auto B = find(b);
    // cerr << A.ss << " " << B.ss << "||\n";
    if(A.ff == B.ff && !((A.ss + B.ss)%2)) { deu = false; return;}
    if(sz[A.ff] < sz[B.ff]) swap(A,B);

    pai[B.ff] = A.ff;
    len[B.ff] = (A.ss + B.ss + 1) % 2;
    sz[A.ff] += sz[B.ff];

}

int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,m; cin >> n >> m;
    for(int i = 1; i <= n; i++) build(i);

    int id = -1;
    for(int i = 1; i <= m; i++)
    {
        int a,b; cin >> a >> b;
        un(a,b);
        if(!deu) {id = i; break;}
    }
    cout << id;
}

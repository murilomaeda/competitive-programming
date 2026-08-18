#include<bits/stdc++.h>
using namespace std;
const int MAXN = 2e5 + 10;

int pai[MAXN], sz[MAXN];
map<char,int> marc[MAXN];

int find(int v)
{
    if(pai[v] == v) return v;
    return pai[v] = find(pai[v]);
}

void un(int a, int b)
{
    a = find(a);
    b = find(b);

    if(a == b) return;

    if(sz[a] < sz[b]) swap(a,b);

    pai[b] = a;
    sz[a] += sz[b];
}

void solve()
{
    int n,k; cin >> n >> k;

    string s,t; cin >> s >> t;

    for(int i = 0; i < n; i++)
    {
        sz[i] = 1;
        pai[i] = i;
    }

    for(int i = 0; i < n - k; i++)
    {
        un(i, i + k);
        un(i, i + k + 1);
    }

    for(int i = 0; i < n; i++)
    {
        find(i);

        marc[pai[i]][s[i]]++;
    }

    bool dah = true;
    for(int i = 0; i < n; i++)
    {
        if(s[i] != t[i])
        {
            if(marc[pai[i]][t[i]] > 0) marc[pai[i]][t[i]]--;
            else dah = false;
        }
    }

    sort(s.begin(), s.end());
    sort(t.begin(), t.end());

    for(int i = 0; i < n; i++)
    {
        if(s[i] != t[i]) dah = false;
    }

    if(dah) cout << "Yes\n";
    else cout << "NO\n";

    for(int i = 0; i < n; i++)
    {
        marc[i].clear();
    }
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int t; cin >> t;
    while(t--) solve();
}

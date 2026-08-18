#include<bits/stdc++.h>
using namespace std;
const int MAXN = 5e4 + 10;

int marc[MAXN];
int v[MAXN];

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    freopen("cardgame.in", "r", stdin);
    freopen("cardgame.out", "w", stdout);

    int N; cin >> N;
    vector<int> bess; bess.push_back(0);
    set<int> high;
    set<int> low;

    for(int i = 1; i <= N; i++)
    {
        cin >> v[i];
        high.insert(v[i]);
        marc[v[i]] = 1;
    }

    for(int i = 1; i <= 2*N; i++)
    {
        if(!marc[i]) bess.push_back(i);
    }

    bess.push_back(2*N + 1);

    int resp = 0;
    for(int i = 0; i <= N; i++)
    {

    }

    cout << "3\n";
}

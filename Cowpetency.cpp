#include<bits/stdc++.h>
using namespace std;

void solve()
{
    int N,Q,C; cin >> N >> Q >> C;

    vector<int> cow[N + 1];
    vector<pair<int,int>> cond(N + 1);
    vector<pair<int,int>> aux(N + 1);
    for(int i = 1; i <= N; i++)
        cin >> cow[i];
    for(int i = 0; i < Q; i++)
        cin >> aux[i].first >> aux[i].second;

    sort(cond.begin(),cond.end());

    for(int i = 1; i < Q; i++)
    {
        if(cond[i].second <)
    }

}
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;

    while(T--)
        solve();
}

#include<bits/stdc++.h>
using namespace std;

void solve()
{
    int N; cin >> N;

    vector<int> v;
    vector<int> dp(N + 2);
    map<int,int> marc;

    for(int i = 1; i <= N; i++)
    {
        int cur; cin >> cur;
        marc[cur]++;
    }

    for(int i = 1; i <= N; i++)
    {
        if(marc[i])
            v.push_back(marc[i]);
    }

    for(int i = v.size() - 1; i >= 0; i--)
    {

    }
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;

    while(T--)
        solve();
}

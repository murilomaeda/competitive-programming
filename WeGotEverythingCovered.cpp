#include<bits/stdc++.h>
using namespace std;

void solve()
{
    int N,K; cin >> N >> K;

    string s;

    for(int i = 1; i <= N; i++)
    {
        string aux;
        for(int j = 0; j < K; j++)
        {
            aux += ('a' + j);
        }
        s += aux;
    }

    cout << s << "\n";
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;

    while(T--)
        solve();
}

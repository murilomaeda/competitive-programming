#include<bits/stdc++.h>
using namespace std;

void solve()
{
    int n; cin >> n;
    vector<int> a(n+1);
    vector<int> b(n+1);

    for(int i = 1; i <= n; i++)
    {
        cin >> a[i] >> b[i];
    }

    int cnt = 0;
    int ant = -1;
    for(int i = 2; i <= n; i++)
    {
        // if(ant == -1) continue;
        int aux = __gcd(a[i]*b[i],a[i-1]*b[i-1]);
        if(aux != ant)
        {
            cnt++;
            ant = 1;
        }
        else if()

        ant = aux;
        cerr << ant << "||\n";
    }

    cout << cnt << "\n";
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int t; cin >> t;
    while(t--) solve();
}

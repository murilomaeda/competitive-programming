#include<bits/stdc++.h>
using namespace std;
const int MAXN = 2e5 + 10;
int SQR = 650;

int freq[SQR][MAXN];

void solve()
{
    int n; cin >> n;

    int lim = sqrt(2*n);

    vector<int> a(n + 1);
    vector<int> b(n + 1);

    for(int i = 0; i < n; i++)
    {
        int onga; cin >> onga;

        a.push_back(onga);
    }

    for(int i = 0; i < n; i++)
    {
        int bonga; cin >> bonga;

        b.push_back(bonga);

        if(a[i] <= lim) freq[a[i]][b[i]]++;
    }

    //caso i == j
    int resp = 0;
    for(int i = 0; i < n; i++)
    {
        if(a[i] <= lim && (a[i]*a[i] - b[i]) <= n)
        {
            resp += freq[a[i]][a[i]*a[i] - b[i]];
        }
    }

    //agora, se i != j;


}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int t; cin >> t;
    while(t--) solve();
}

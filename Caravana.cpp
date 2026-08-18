#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e3 + 10;
int v[MAXN];
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;

    int tot = 0;

    for(int i = 0; i < n; i++)
    {
        cin >> v[i];
        tot += v[i];
    }

    int ideal = tot / n;

    for(int i = 0; i < n; i++) cout << ideal - v[i] << "\n";
}

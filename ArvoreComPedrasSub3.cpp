#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e5 + 10;

int v[MAXN], mx[MAXN];
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;

    for(int i = 1; i <= n; i++)
    {
        cin >> v[i];
    }

    int resp = n + 1;
    for(int i = 1; i <= n; i++)
    {
        if(v[i] == 0) mx[i] = mx[i-1] + 1;

        if(v[i] == 1) resp = min(resp, mx[i - 1]);
    }

    resp = min(resp, mx[n]);
    cout << n - resp;
}

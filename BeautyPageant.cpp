#include<bits/stdc++.h>
using namespace std;

int v[55];
int cnt = 0;
int n,k;

bool print(int sz)
{
    vector<int> base;
    for(int i = n-1; i > n-1-(sz-1); i--) base.push_back(v[i]);

    for(int i = 0; i < n-(sz-1); i++)
    {
        if(cnt >= k) return false;

        cout << sz << " ";

        for(int i = 0; i < base.size(); i++) cout << base[i] << " ";
        cout << v[i] << "\n";
        cnt++;
    }
    return true;
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);
    cin >> n >> k;
    for(int i = 0; i < n; i++) cin >> v[i];
    sort(v, v + n);

    for(int i = 1; i <= n; i++)
    {
        bool aux = print(i);
        if(!aux) return 0;
    }
}

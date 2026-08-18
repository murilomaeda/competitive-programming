#include<bits/stdc++.h>
using namespace std;
int v[50];
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,k; cin >> n >> k;
    for(int i = 0; i < k; i++)
    {
        cin >> v[i];
    }


    int cnt = 0;
    for(int i = 1; i <= n; i++)
    {
        bool vai = true;
        for(int j = 0; j < k; j++)
        {
            if(i % v[j] == 0) vai = false;
        }

        if(vai) cnt++;
    }


    cout << cnt;
}

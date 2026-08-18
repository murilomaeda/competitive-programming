#include<bits/stdc++.h>
using namespace std;

void solve()
{
    int N; cin >> N;
    vector<int> v(N + 1);

    int INF = N + 10;

    for(int i = 1; i <= N; i++)
        cin >> v[i];

    int a = INF, b = INF;
    int resp = 0;

    for(int i = 1; i <= N; i++)
    {
        if(v[i] > a && v[i] > b)
        {
            if(a < b)
                a = v[i];
            else
                b = v[i];
            resp++;
        }
        else if(v[i] > a && v[i] <= b)
        {
            b = v[i];
        }
        else if(v[i] <= a && v[i] > b)
        {
            a = v[i];
        }
        else
        {
            if(a < b)
                a = v[i];
            else
                b = v[i];
        }
    }
    cout << resp << "\n";
}
int main()
{
    int T; cin >> T;

    while(T--)
        solve();
}

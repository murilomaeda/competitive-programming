#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e6 + 10;
int v[MAXN];

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n,d; cin >> n >> d;
    int sum = 0;

    for(int i = 0; i < n; i++)
    {
        cin >> v[i];
        sum += v[i];
    }

    int l = 0, r = 0;
    int scur = v[0];

    int resp = 0;
    while(l <= r && r < n)
    {
        if(scur == d)
        {
            resp++;
            r++;
            scur += v[r];
        }
        else if(l == r)
        {
            r++;
            scur += v[r];
        }
        else if(scur > d)
        {
            scur -= v[l];
            l++;
        }
        else if(scur < d)
        {
            r++;
            scur += v[r];
        }
    }

    scur = 0;
    l = 0, r = 1;
    scur = 0;
    int outro = sum - d;

    while(l < r && r < n)
    {
        if(scur == outro)
        {
            resp++;
            scur += v[r];
            r++;
        }
        else if(l == r - 1)
        {
            scur += v[r];
            r++;
        }
        else if(scur > outro)
        {
            l++;
            scur -= v[l];
        }
        else if(scur < outro)
        {
            scur += v[r];
            r++;
        }
    }

    cout << resp << "\n";
}

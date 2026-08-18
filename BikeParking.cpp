#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 3e5 + 10;

int x[MAXN],y[MAXN];

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;

    for(int i = 1; i <= N; i++)
        cin >> x[i];

    int falta = 0;
    for(int i = 1; i <= N; i++)
    {
        cin >> y[i];
        falta += y[i];
    }

    set<pair<int,int>> disp;
    int resp = 0;
    for(int i = 1; i <= N; i++)
    {

        while(!disp.empty() && y[i] > 0)
        {
            auto [val,qt] = *disp.begin(); disp.erase(disp.begin());

            if(y[i] >= qt)
            {
                y[i] -= qt;
                resp += qt;
                falta -= qt;
                x[-val] = 0;
            }
            else
            {
                resp += y[i];
                qt -= y[i];
                falta -= y[i];
                disp.insert({val,qt});
                y[i] = 0;
            }
        }

        // cerr << i << " " << resp << "\n";

        disp.insert({-i,x[i]});
    }

    for(auto [val,qt] : disp)
    {
        val = abs(val);
        x[val] = qt;
    }

    for(int i = 1; i <= N; i++)
    {
        if(x[i] != 0 && y[i] != 0)
        {
            falta -= min(x[i],y[i]);
        }
    }

    // cerr << falta << "\n";

    resp -= falta;

    cout << resp << "\n";
}

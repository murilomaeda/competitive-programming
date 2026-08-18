#include<bits/stdc++.h>
using namespace std;

void solve()
{
    int N,K,L; cin >> N >> K >> L;

    K *= 2;
    L *= 2;

    vector<int> a(N + 1);
    for(int i = 1; i <= N; i++)
    {
        cin >> a[i];
        a[i] *= 2;
    }

    double T = a[1];
    vector<double> b(N + 2);
    b[1] = 0;
    b[N + 1] = L;

    for(int i = 2; i <= N; i++)
    {
        if(b[i - 1] + K <= a[i] - T)
        {
            b[i] = (a[i] - T + b[i - 1] + K)/((double) 2);
            T += (a[i] - T) - b[i];
        }
        else if(a[i] - T <= b[i - 1] + K && b[i - 1] + K <= a[i] + T)
        {
            b[i] = b[i - 1] + K;
        }
        else
        {
            b[i] = a[i] + T;
        }
    }

    int resp = (a[1] + L);

    for(int i = 1; i <= N; i++)
    {
        // cerr << b[i] << "||\n";
        double aux = (min(K,(int) (b[i + 1] - b[i])));
        resp -= (int) aux;
    }

    cout << resp << "\n";
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;

    while(T--)
        solve();
}

#include<bits/stdc++.h>
using namespace std;
const int MAXN = 5e3 + 10;

int sum[MAXN];

int main()
{
    int n; cin >> n;

        for(int i = 1; i <= n - 1; i++)
        {
            cout << "? " << i << " " << i + 1 << "\n";
            cin >> sum[i];
        }
        int aux;
        cout << "? " << 1 << " " << 3 << "\n";
        cin >> aux;

        int ini = sum[1] - sum[2] + aux;
        ini /= 2;

        cout << "! " << ini << " ";
        int ant = ini;
        for(int i = 2; i <= n; i++)
        {
            cout << sum[i-1] - ant << " ";
            ant = sum[i-1] - ant;
        }
}

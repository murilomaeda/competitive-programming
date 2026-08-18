#include<bits/stdc++.h>
#define int long long
using namespace std;


int toInt(string s)
{
    int aux = 0;
    for(int i = 0; i < s.size(); i++)
    {
        // cerr << s[i] - '0' << "||\n";
        int p = 1;
        for(int j = 0; j < s.size() - i - 1; j++)  p *= 10;
        // cerr << (s[i] - '0')*(p) << "||\n";
        aux += (s[i] - '0')*(p);
    }
    return aux;
}
void solve()
{
    int N; cin >> N;

    if(N == 1)
        cout << "1\n";
    else
    {
        string bong = "196";
        for(int i = 1; i <= N - 3; i++) bong += '0';
        cout << bong;
        cout << "\n";

        for(int i = 0; i <= (N - 3)/2; i++)
        {
            string aux;
            aux += '1';
            for(int j = 0; j < i; j++)
                aux += '0';
            aux += '6';
            for(int j = 0; j < i; j++)
                aux += '0';
            aux += '9';
            while(aux.size() < N)
                aux += '0';
            cout << aux << "\n";
        }

        for(int i = 0; i <= (N - 3)/2; i++)
        {
            string aux;
            aux += '9';
            for(int j = 0; j < i; j++)
                aux += '0';
            aux += '6';
            for(int j = 0; j < i; j++)
                aux += '0';
            aux += '1';
            while(aux.size() < N)
                aux += '0';
            cout << aux << "\n";
        }

    }
}
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int T; cin >> T;
    while(T--)
        solve();
}

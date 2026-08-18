#include<bits/stdc++.h>
using namespace std;

bool check(string s)
{
    for(int i = 0; i < s.size(); i++)
    {
        if(s[i] == '0') return false;
    }
    return true;
}

void solve()
{
    int N; cin >> N;

    string s; cin >> s;
    // vector<int> inv(N);
    int resp = 1;
    for(int k = 2; k <= N; k++)
    {
        string aux = s;
        //Updates to cur
        vector<int> inv(N + 1);
        //Current number of inversions
        int cur = 0;
        for(int i = 0; i <= N - k; i++)
        {
            cur += inv[i];

            if(s[i] == '0')
            {
                if(cur%2 == 1)
                    aux[i] = '1';
                else
                {
                    aux[i] = '1';
                    cur++;
                    inv[i + k] = -1;
                }
            }
            else
            {
                if(cur%2 == 1)
                {
                    aux[i] = '1';
                    cur++;
                    inv[i + k] = -1;
                }
                else
                {
                    aux[i] = '1';
                }
            }
        }

        for(int i = N - k + 1; i < N; i++)
        {
            cur += inv[i];

            if(s[i] == '0')
            {
                if(cur%2 == 1)
                    aux[i] = '1';
                else
                    aux[i] = '0';
            }
            else
            {
                if(cur%2 == 0)
                    aux[i] = '1';
                else
                    aux[i] = '0';
            }
        }

        // cerr << k << " " << aux << "\n";
        if(check(aux))
            resp = k;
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

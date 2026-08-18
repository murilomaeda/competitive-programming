#include<bits/stdc++.h>
using namespace std;

void solve()
{
    int N; cin >> N;

    int curSum = 0;
    vector<int> v(N + 1), marc(N + 1);

    for(int i = 1; i <= N; i++)
    {
        cin >> v[i];
        curSum += v[i];
    }

    int cnt = 0;
    for(int i = 2; i <= N; i++)
    {
        if(v[i] == 1 && curSum > 0)
        {
            cnt++;
            marc[i-1] = -1;
            marc[i] = 1;
            curSum -= 2;
            i++;
        }
        else if(v[i] == -1 && curSum < 0)
        {
            cnt++;
            marc[i-1] = -1;
            marc[i] = 1;
            curSum += 2;
            i++;
        }
    }

    if(curSum != 0)
    {
        cout << "-1\n";
    }
    else
    {
        cout << N - cnt << "\n";

        for(int i = 1; i <= N; i++)
        {
            if(marc[i] == 0)
            {
                cout << i << " " << i << "\n";
            }

            if(marc[i] == -1)
                cout << i << " ";
            if(marc[i] == 1)
                cout << i << "\n";
        }
    }

}
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;

    while(T--)
        solve();
}

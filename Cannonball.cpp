#include<bits/stdc++.h>
using namespace std;
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N,S; cin >> N >> S;

    vector<pair<int,int>> v(N + 1);
    vector<int> marc(N + 1);
    for(int i = 1; i <= N; i++)
    {
        cin >> v[i].first >> v[i].second;
    }

    int p = 1;
    int pos = S;
    int cnt = 0;
    while(pos > 0 && pos <= N && cnt <= N*sqrt(N))
    {
        cnt++;
        if(v[pos].first == 1 && abs(p) >= v[pos].second)
            marc[pos] = 1;

        if(v[pos].first == 0)
        {
            if(p < 0)
            {
                p = abs(p);
                p += v[pos].second;
            }
            else
            {
                p *= -1;
                p -= v[pos].second;
            }
        }

        pos += p;
    }

    int resp = 0;
    for(int i = 1; i <= N; i++)
        if(marc[i])
            resp++;
    cout << resp;
}

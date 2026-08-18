#include <bits/stdc++.h>
using namespace std;
#define int long long

int32_t main()
{
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    int N; cin >> N;
    int q = 0; vector<int> v;
    while ((q*(q-1LL))/2LL < N)
    {
        ++q;
        cout << "? ";
        for (int i = 1; i <= N; i++) cout << uniform_int_distribution<int>(1, (int)1e15)(rng) << " ";
        cout << endl;
        int resp; cin >> resp;
        v.push_back(resp);
    }

    vector<int> queries;
    for (int i = 0; i < v.size(); i++)
        for (int j = i+1; j < v.size(); j++)
        {
            if (queries.size() >= N) break;
            queries.push_back(v[i] + v[j]);
        }

    cout << "? "; for (auto x : queries) cout << x << " "; cout << endl;
    int resp; cin >> resp;
    cout << "! 2 1" << endl;
    for (int i = 0; i < v.size(); i++)
    {
        for (int j = i+1; j < v.size(); j++)
        {
            if (v[i] + v[j] == resp)
            {
                cout << v[i] << " " << v[j] << endl;
                cout << resp << endl;
                return 0;
            }
        }
    }
}

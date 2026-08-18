#include<bits/stdc++.h>
using namespace std;

bool cmp(pair<int,int> a, pair<int,int> b)
{
    if(a.second == b.second) return a.first < b.first;
    return a.second < b.second; 
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;

    vector<pair<int,int>> v;

    for(int i = 1; i <= N; i++)
    {
        int a,b; cin >> a >> b;

        v.push_back({a,b});
    }


    sort(v.begin(),v.end(),cmp);
    int resp = 0;

    resp++;
    int ant = v[0].second;
    for(int i = 1; i < v.size(); i++)
    {
        if(v[i].first >= ant) {resp++; ant = v[i].second;}
    }

    cout << resp << "\n";
}
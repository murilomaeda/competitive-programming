#include<bits/stdc++.h>
using namespace std;

int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;
    // int mx = 0;

    vector<int> binga;
    for(int i = 1; i <= n; i++)
    {
        int aux; cin >> aux;
        binga.push_back(aux);
    }

    sort(binga.begin(),binga.end(),greater<int>());

    int resp = 0;
    for(int i = 0; i < binga.size(); i++)
    {
        // cerr << binga[i + 1] << " " << i + 1 << "||\n";
        if(i + 1 <= binga[i]) resp = i + 1;
    }

    cout << resp;

}

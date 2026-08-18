#include<bits/stdc++.h>

using namespace std;


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;
    vector<int> a(N + 1),b(N + 1);

    map<int,int> marc;

    for(int i = 1; i <= N; i++)
    {
        cin >> a[i];
    }

    for(int i = 1; i <= N; i++)
    {
        if(!marc[a[i]]) b[i] = -1;
        else b[i] = marc[a[i]];

        marc[a[i]] = i;

        cout << b[i] << " ";
    }

    cout << "\n";
}

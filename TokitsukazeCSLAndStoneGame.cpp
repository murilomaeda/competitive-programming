#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 1e5 + 10;

map<int,int> marc;
int32_t main()
{
    int N; cin >> N;
    vector<int> v;

    bool insta = false;
    int cnt = 0;
    int sum = 0;
    int rep = 0;
    for(int i = 0; i < N; i++)
    {
        int a; cin >> a;
        sum += a;
        v.push_back(a);
        marc[a]++;
        if(marc[a] >= 2) {cnt++; rep = a;}
        if(marc[a] > 2 || marc[0] >= 2 || cnt >= 2) insta = true;
    }

    if(marc[rep - 1] == 1) insta = true;

    if(insta)
    {
        cout << "cslnb" << "\n";
        return 0;
    }

    int dif = (N - 1)*N/2 - sum;

    if(dif%2 == 0)
    {
        cout << "cslnb\n";
    }
    else
    {
        cout << "sjfnb\n";
    }


}

#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 250010;

int a[MAXN];

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;

    for(int i = 1; i <= n; i++)
        cin >> a[i];

    multiset<pair<int,int>> selected;
    int cursum = 0;
    for(int i = 1; i <= n; i++)
    {
        cursum += a[i];
        int aux; cin >> aux;
        selected.insert({aux,i});
        cursum -= aux;

        if(cursum < 0)
        {
            cursum += (*(--selected.end())).first;
            selected.erase((--selected.end()));
        }
    }

    set<int> answer;
    cout << selected.size() << "\n";
    while(!selected.empty())
    {
        answer.insert((*selected.begin()).second);
        selected.erase(selected.begin());
    }

    while(!answer.empty())
    {
        cout << *answer.begin() << " ";
        answer.erase(answer.begin());
    }

}

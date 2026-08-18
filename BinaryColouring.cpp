#include<bits/stdc++.h>
using namespace std;

void add(int id, vector<int> &resp)
{
    if(id >= resp.size()) return;
    if(resp[id] == 1)
    {
        resp[id] = 0;
        add(id + 1,resp);
    }
    else
        resp[id]++;
}

void solve()
{
    int x; cin >> x;
    vector<int> resp(60);

    for(int i = 0; i <= 30; i++)
    {
        if(x & (1 << i))
            resp[i] = 1;
    }

    int last = 0;
    for(int i = 0; i < 50; i++)
    {
        if(resp[i] == 1) last = i;

        if(resp[i] == 1 && resp[i + 1] == 1)
        {
            resp[i] = -1;
            resp[i + 1] = 0;
            add(i+2,resp);
        }
    }

    cout << last + 1 << "\n";
    for(int i = 0; i <= last; i++)
    {
        cout << resp[i] << " ";
    }
    cout << "\n";

}
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;

    while(T--)
        solve();
}

#include<bits/stdc++.h>
#define INF 0x3f3f3f3f3f3f3f3f
#define int long long
using namespace std;

int getDot(int sz, int day)
{
    if(sz <= 0) return 0;
    if(day == 0) return sz;
    if(sz <= 2*day + 1) return 1;
    return getDot(sz - (4*day + 2),day) + 2;
}
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;
    string s; cin >> s;

    vector<int> v(N + 1);
    for(int i = 1; i <= N; i++)
    {
        if(s[i - 1] == '1') v[i] = 1;
        else v[i] = 0;
    }

    int curSize = 0;
    int mxDia = INF;
    for(int i = 1; i <= N; i++)
    {
        if(v[i] == 1) curSize++;
        else
        {
            if(curSize == 0) continue;
            mxDia = min(mxDia,(curSize - 1)/2);
            curSize = 0;
        }
    }
    if(curSize != 0) mxDia = min(mxDia,(curSize - 1)/2);

    int resp = 0;
    curSize = 0;
    for(int i = 1; i <= N; i++)
    {
        if(v[i] == 1) curSize++;
        else
        {
            if(curSize == 0) continue;

            resp += getDot(curSize,mxDia);
            curSize = 0;
        }
    }
    if(curSize != 0) resp += getDot(curSize,mxDia);
    cout << resp;
}

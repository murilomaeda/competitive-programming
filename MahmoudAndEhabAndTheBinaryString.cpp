#include<bits/stdc++.h>
using namespace std;

int pos0 = -1, pos1 = -1;
int n1,N;
int cnt = 0;

int query1(int ini, int fim)
{
    cnt++;
    if(cnt > 15)
        while(1) {}

    string s;
    for(int i = 1; i < ini; i++)
    {
        s += "0";
    }

    for(int i = ini; i <= fim; i++)
        s += "1";

    for(int i = fim + 1; i <= N; i++)
        s += "0";

    cout << "? " << s << "\n";
    cout.flush();
    int resp; cin >> resp;
    return resp;
}

void solve(int ini, int fim)
{
    if(pos0 != -1 && pos1 != -1) return;

    int m = (ini + fim)/2;

    int esq = query1(ini,m);

    if(abs(n1 - esq) == m - ini + 1)
    {
        if(n1 - esq > 0)
        {
            pos1 = ini;
        }
        else
        {
            pos0 = ini;
        }

        solve(m+1,fim);
    }
    else
    {
        solve(ini,m);
    }
}

int main()
{
    cin >> N;

    string s;

    for(int i = 1; i <= N; i++)
        s += "0";

    cout << "? " << s << "\n";
    cout.flush();
    cin >> n1;


    solve(1,N);

    cout << "! " << pos0 << " " << pos1 << "\n";
    cout.flush();
}

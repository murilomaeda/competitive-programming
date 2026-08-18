#include<bits/stdc++.h>
using namespace std;
string seq;
string n;

int resp = 0;

bool check(int ini, int fim)
{
    if(fim - ini + 1 > n.size()) return false;
    if(fim - ini + 1 < n.size()) return true;

    for(int i = 0; i < n.size(); i++)
    {
        if(seq[ini + i] < n[i]) return true;
        else if(seq[ini + i] > n[i]) return false;
    }
    return true;
}

void cnt(int id)
{
    // cerr << id << "||\n";
    if(id >= seq.size())
    {
        // cerr << "bonga";
        cerr << "\n";
        resp ++;
        return;
    }

    for(int i = 0; id + i < seq.size(); i++)
    {
        if(seq[id + i + 1] == '0') continue;
        if(check(id,id+i)) {cerr << seq[id] << " " << seq[id+i] << "||\n"; cnt(id+i+1);}
    }
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin >> n;
    cin >> seq;

    cerr << n << "\n" << seq << "\n";
    cnt(0);

    cout << resp;
}

#include<bits/stdc++.h>
using namespace std;

int calcResp(string s)
{
    int resp = 0;
    for(int i = 0; i < s.size() - 1; i++)
    {
        resp += (s[i] == '1')*10;
        resp += (s[i + 1] == '1');
    }

    return resp;
}

void solve()
{
    int N,K; cin >> N >> K;

    string s; cin >> s;

    int rightmost = -1;
    for(int i = 0; i < s.size(); i++)
        rightmost = (s[i] == '1') ? i : rightmost;

    int leftmost = -1;
    for(int i = s.size() - 1; i >= 0; i--)
        leftmost = (s[i] == '1') ? i : leftmost;

    if(rightmost == -1)
    {
        cout << calcResp(s) << "\n";
        return;
    }
    else if(rightmost == leftmost)
    {
        if(s.size() - 1 - rightmost <= K) swap(s[s.size() - 1],s[rightmost]);
        else if(leftmost <= K) swap(s[0],s[leftmost]);

        cout << calcResp(s) << "\n";
    }
    else
    {
        if(s.size() - 1 - rightmost <= K) {swap(s[s.size() - 1],s[rightmost]); K -= s.size() - 1 - rightmost;}
        if(leftmost <= K) {swap(s[0],s[leftmost]);}
        // cerr << s << "||\n";
        cout << calcResp(s) << "\n";
    }

}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;

    while(T--)
        solve();
}

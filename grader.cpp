#include <bits/stdc++.h>
using namespace std;
vector<bool> _v;
// int N; double P;
int N, T; double P, F;
long long Q = 0;
long long totQ = 0;

bool test_students(vector<bool> s, int _N)
{
    ++Q;
    int N = _v.size();
    assert(s.size() == N);
    bool resp = 0;
    for (int i = 0; i < N; i++) if (s[i] && _v[i]) resp = 1;
    return resp;
}

void answer(vector<bool> resp)
{
    assert(resp.size() == _v.size());
    if (resp == _v) {totQ += Q; Q = 0;}
    else
    {
        cout << "Wrong answer: " << endl;
        cout << "v: "; for (auto x : _v) cout << x; cout << endl;
        cout << "resp: "; for (auto x : resp) cout << x; cout << endl;
        exit(0);
    }
    Q = 0;
}

vector<bool> find_positive(int N, double P);

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    // cin >> N >> P >> T >> F;
    N = 1000;
    P = 0.104571;
    T = 300;
    F = 490.3;
    for (int t = 1; t <= T; t++)
    {
        vector<bool> v(N);
        mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
        for (int i = 0; i < N; i++)
        {
            int r = uniform_int_distribution<int>(0, (int)1e9)(rng);
            v[i] = (r <= (int)(P * 1e9));
        }
        _v = v;
        answer(find_positive(N, P));
    }
    double avg = (long double)totQ / T;
    cout << "avg queries: " << avg << ", points: " << (avg <= F ? 90 : 90 * (F / (F + 4 * (avg - F)))) << endl;
}

#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e3 + 10;
int q[MAXN],cur[MAXN], resp[MAXN], rev[MAXN];

void recalc(int x)
{
	if(cur[x] == 0) return;
	if(cur[x] == 1) q[x] = q[x + 1] + 1;
	else q[x] = q[x + 2] + 1;
}

int query(int x, int type)
{
	if(type == 1)
	{
		cout << "swap " << x << endl;
		swap(cur[x],cur[x + 1]);
		recalc(x + 1);
		recalc(x);
		swap(rev[x],rev[x+1]); 
		return 0;
	}
	else
	{
		cout << "throw " << x << endl;
		int resp; cin >> resp;
		q[x] = resp;
		return resp;
	}
}

void descobreDif(int id)
{
	query(id,2);
	recalc(id + 1);
	recalc(id);
	int orig = rev[id];
	// cerr << id << " " << orig << " " << cur[id] << " " << q[id] << " " << q[id + 1] << "||\n";
	if(q[id] == q[id + 1] + 1) {resp[orig] = 1; cur[id] = 1;}
	else {resp[orig] = 2; cur[id] = 2;}
}

void descobreEq(int id)
{
	query(id,2);
	recalc(id + 1);
	recalc(id);
	int orig = rev[id];
	if(q[id] == q[id + 2] + 1) {resp[orig] = 2; cur[id] = 2;}
	else {resp[orig] = 1; cur[id] = 1;}
}

void solve()
{
	int N; cin >> N;

	for(int i = 1; i <= N; i++) rev[i] = i;

	//Descubro os dois últimos
	int aux = query(N - 1,2);
	if(q[N - 1] == 1) {resp[N - 1] = 2; cur[N - 1] = 2;}
	else {resp[N - 1] = 1; cur[N - 1] = 1;}
	recalc(N);
	recalc(N - 1);
	query(N-1,1);
	descobreDif(N - 1);

	int at = N - 2;
	//Agora lido com o caso de N ímpar
	if(N%2 == 1)
	{
		cerr << "entrou" << "\n";
		query(N - 2,1);
		query(N - 1,2);
		if(q[N - 1] == 1) {resp[N - 2] = 2; cur[N - 1] = 2;}
		else {resp[N - 2] = 1; cur[N - 1] = 1;}
		recalc(N);
		recalc(N - 1);
		recalc(N - 2);
		at = N - 3;
	}

	while(at > 1)
	{
		if(q[at + 1] != q[at + 2])
		{
			descobreDif(at);
			query(at - 1,1);
			descobreDif(at);
		}
		else
		{
			descobreEq(at - 1);
			query(at - 1,1);
			descobreEq(at - 1);
		}
		at -= 2;
	}


	cout << "! ";
	for(int i = 1; i <= N; i++)
	{
		q[i] = 0;
		cur[i] = 0;
		rev[i] = i;
		cout << resp[i] << " ";
	}
	cout << endl;



}

int main()
{
	int T; cin >> T;

	while(T--)
		solve();
}
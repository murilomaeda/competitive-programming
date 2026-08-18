#include<bits/stdc++.h>
using namespace std;

struct jogador
{
	vector<int> cartas;
	bool passada;
	jogador()
	{
		cartas = vector<int>(14);
		passada = false;
	}

	void recebe(int carta)
	{
		if(carta == 0) passada = true;
		cartas[carta]++;
	}

	int jogada()
	{
		if(!passada && cartas[0] == 1) {cartas[0] = 0; return 0;}
		pair<int,int> menor = {14,14};
		for(int i = 1; i < 14; i++)
		{
			if(cartas[i] == 0) continue;
			menor = min(menor,make_pair(cartas[i],i));
		}
		cartas[menor.second]--;
		return menor.second;
	}

	bool ganhou()
	{
		if(cartas[0] != 0) return false;
		pair<int,int> maior = {0,0};
		for(int i = 1; i < 14; i++) maior = max(maior,make_pair(cartas[i],i));

		if(maior.first == 4) return true;
		return false;
	}
};

int converte(char c)
{
	if(c == 'A') return 1;
	if(c == '2') return 2;
	if(c == '3') return 3;
	if(c == '4') return 4;
	if(c == '5') return 5;
	if(c == '6') return 6;
	if(c == '7') return 7;
	if(c == '8') return 8;
	if(c == '9') return 9;
	if(c == 'D') return 10;
	if(c == 'Q') return 11;
	if(c == 'J') return 12;
	if(c == 'K') return 13;
	return -100000;
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,K; cin >> N >> K;

	vector<jogador> v;

	for(int i = 0; i < N; i++)
	{
		v.push_back(jogador());

		string s; cin >> s;

		for(char c : s) v[i].recebe(converte(c));
	}
	
	v[K - 1].recebe(0);
	int cur = K - 1;

	for(int i = 0; i < N; i++)
	{
		if(v[i].ganhou())
		{
			cout << i + 1 << "\n";
			return 0;
		}
	}

	while(1)
	{
		int passou = v[cur].jogada();
		int nxt = (cur + 1)%N;
		bool a = v[cur].ganhou();
		v[nxt].recebe(passou);
		if(v[cur].passada) v[cur].passada = false;

		if(a)
		{
			cout << cur + 1 << "\n";
			return 0;
		}
		cur = nxt;
	}
}
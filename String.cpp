#include<bits/stdc++.h>
using namespace std;
int main()
{
	cin.tie(0)->sync_with_stdio(0);

	//Vamos supor que eu recebo uma string S e eu quero saber se ela tem todas as letras do alfabeto
	string s = "the quick brown fox jumps over the lazy dog";
	int marc[26];

	for(int i = 0; i < 26; i++)
		marc[i] = 0;

	for(int i = 0; i < s.size(); i++)
	{
		marc[s[i] - 'a'] = 1;
	}

	bool temTodas = true;
	for(int i = 0; i < 26; i++)
	{
		if(marc[i] == 0)
			temTodas = false;
	}

	if(temTodas) cout << "Tem todas as letras\n";
	else cout << "Nao tem todas as letras\n";

	//Recebemos uma string S e queremos converter as letras de maiúsculas para mínuscula e vice versa
	s = "The Quick Brown Fox Jumps Over The Lazy Dog";

	for(int i = 0; i < s.size(); i++)
	{
		//Checamos se a letra é maiúscula
		if('A' <= s[i] && s[i] <= 'Z')
			s[i] += 32;
		else if('a' <= s[i] && s[i] <= 'z')
			s[i] -= 32;
	}

	cout << s << "\n";
}
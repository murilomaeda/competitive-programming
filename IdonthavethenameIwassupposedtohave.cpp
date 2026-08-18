#include<bits/stdc++.h>
using namespace std;

bool leading(string s)
{
	if(s[0] == ' ') return true;
	return false;
}
bool trailing(string s)
{
	if(s[s.size() - 1] == ' ') return true;
	return false;
}

bool consec(string s)
{
	for(int i = 0; i < s.size() - 1; i++)
	{
		if(s[i] == ' ' and s[i + 1] == ' ') return true;
	}

	return false;
}

bool dig(char c)
{
	return ('0' <= c and c <= '9');
}

bool letter(char c)
{
	return (('a' <= c and c <= 'z') or ('A' <= c and c <= 'Z'));
}

vector<char> symbols = {'!','?','.',',',';','$','#','^','{','}','_','=','+','*'};
bool alphabet(string s)
{
	for(int i = 0; i < s.size(); i++)
	{
		if(s[i] != ' ' and !('a' <= s[i] and s[i] <= 'z') and !('A' <= s[i] and s[i] <= 'Z') and !('0' <= s[i] and s[i] <= '9'))
		{
			bool in = false;

			for(char c : symbols)
			{
				if(s[i] == c) in = true;
			}
			if(!in) return false;
		}
	}

	return true;
}

bool alphanumeric(string s)
{
	for(int i = 0; i < s.size(); i++)
	{
		if(!dig(s[i]) and !letter(s[i]))
		{
			return false;
		}
	}

	return true;
}

bool number(string s)
{
	if(s.size() == 0) return false;

	if(s.size() > 1 and s[0] == '0') return false;

	for(int i = 0; i < s.size(); i++)
	{
		if(s[i] != '.' and !dig(s[i])) return false;
	}
	return true;
}

bool integer(string s)
{
	if(!number(s)) return false;
	for(int i = 0; i < s.size(); i++)
	{
		if(!dig(s[i])) return false;
	}
	return true;
}
bool subsup_test(string X, string Y)
{
	if(X.size() == 0 or !alphanumeric(X)) return false;
	if(!integer(Y)) return false;
	return true;
}

bool subsup(string s)
{
	vector<bool> marc(s.size(),false);
	for(int i = 0; i < s.size(); i++)
	{
		if(s[i] == '_' and i < s.size() - 1 and s[i + 1] != '{') return false;
		if(s[i] == '^' and i < s.size() - 1 and s[i + 1] != '{') return false;

		if(s[i] == '{')
		{
			if(i == 0 or (s[i - 1] != '_' and s[i - 1] != '^')) return false;
			marc[i] = true;
			string X = "",Y = "";
			for(int j = i + 1; j < s.size(); j++)
			{
				if(s[j] == '}')
				{
					marc[j] = true;
					Y = s.substr(i+1,j - (i + 1));
					break;
				}
			}
			if(Y.size() == 0) return false;

			for(int j = i - 2; j >= 0; j--)
			{
				if(s[j] == ' ')
				{
					X = s.substr(j + 1,(i - 1) - (j + 1));
					break;
				}
			}
			if(X.size() == 0) X = s.substr(0,i - 1);
			if(!subsup_test(X,Y)) return false;
		}
	}
	for(int i = 0; i <s.size(); i++)
	{
		if(s[i] == '}' and !marc[i]) return false;
	}

	return true;
}



bool digits(string s)
{
	for(int i = 0; i < s.size(); i++)
	{
		if(dig(s[i]))
		{
			if(i != 0 and !(dig(s[i - 1]) or letter(s[i - 1])))
			{
				if(s[i - 1] != '{' and s[i - 1] != ' '){return false;}

			}

			if(i != s.size() - 1 and !(dig(s[i + 1]) or letter(s[i + 1])))
			{
				if(s[i + 1] != '}' and s[i + 1] != '^' and s[i + 1] != '}' and s[i + 1] != '_' and s[i + 1] != ' ') {return false;}
			}
		}
	}

	return true;
}

bool numbers(string s)
{
	for(int i = 0 ; i < s.size() - 1; i++)
	{
		if(s[i] == ' ' and dig(s[i + 1]))
		{
			bool ehNumero = true;
			string num;
			for(int j = i + 1; j < s.size(); j++)
			{
				if(s[j] == ' ')
				{
					num = s.substr(i + 1, j - (i + 1));
					break;
				}

				if(!dig(s[j])) 
				{
					ehNumero = false;
					break;
				}
			}

			if(ehNumero and num.size() == 0)
			{
				num = s.substr(i + 1, s.size() - (i + 1));
			}

			if(ehNumero)
			{
				if(!number(num)) {return false;}
			}
		}
	}
	return true;
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N; cin.ignore();

	bool ok = true;
	for(int i = 1; i <= N; i++)
	{
		string s;
		getline(cin,s);
		if(!alphabet(s)) ok = false;
		if(leading(s) or trailing(s) or consec(s)) ok = false;
		if(!subsup(s)) ok = false;
		if(!digits(s)) ok = false;
		if(!numbers(s)) ok = false;
		cerr << ok << "||\n";
	}

	if(ok) cout << "Ok\n";
	else cout << "Validation failed\n";
}
#include <iostream>
#include <chrono>
#include <vector>
#include <set>
#include <random>
#include <fstream>
#include <algorithm>
#include <bits/stdc++.h>

using namespace std;
using namespace std::chrono;

const string NAME = "tem";
const string MAIN = "main.exe";
const string TEST = "test.exe";
const int NTEST = 10;

mt19937_64 rng(chrono::high_resolution_clock::now().time_since_epoch().count());

long long Rand(long long l, long long h) {
	return uniform_int_distribution<long long>(l, h)(rng);
}
string generateValidBrackets(int n) {
    if (n % 2 != 0) return ""; // A valid string needs an even length
    
    vector<char> brackets(n);   // Temporary array for storing brackets
    int open = n / 2, close = n / 2; // Track the number of available open '(' and close ')'

    for (int i = 0; i < n; ++i) {
        if (open > 0 && close > 0) {
            // Randomly choose to place '(' or ')'
            if (Rand(0, 1) == 0 && open > 0) {
                brackets[i] = '(';
                open--;
            } else if (close > open) {
                brackets[i] = ')';
                close--;
            } else {
                brackets[i] = '(';
                open--;
            }
        } else if (open > 0) {
            brackets[i] = '(';
            open--;
        } else {
            brackets[i] = ')';
            close--;
        }
    }

    // Convert the vector to a string and return it
    return string(brackets.begin(), brackets.end());
}
void write_file(const string& dir){
	freopen(dir.c_str(), "r", stdin);
	string line;
	while(getline(cin, line)){
		cout << line << '\n';
	}

	cin.clear();
	freopen("CON", "r", stdin);
}

#define int long long
typedef long long ll;
signed main()
{
    srand(time(NULL));
    for (int iTest = 1; iTest <= 20000; iTest++)
    {
        ofstream inp((NAME  + ".inp").c_str());	

		int t = 1;
		//inp << t << '\n';
		while(t--){
			int n = Rand(2, 6);
			inp << n << '\n';
			vector<int> s(n + 1), p(n + 1), e(n + 1), a(n + 1);
			int delta = 10;
			for(int i = 1; i <= n; ++i){
				int bound = p[i - 1] + delta;
				s[i] = Rand(e[i - 1], bound - 1);
				p[i] = Rand(s[i] + 1, bound);
				e[i] = Rand(p[i], bound);
				a[i] = Rand(1, 10);

				inp << s[i] << ' ' << p[i] << ' ' << e[i] << ' ' << a[i] << '\n';
			}
		}
		inp.close();

        system((MAIN).c_str());
		system((TEST).c_str());

        if (system(("fc " + NAME + ".out " + NAME + ".ans").c_str()) != 0)
        {
            cout << "Test " << iTest << ": WRONG!\n";

			freopen("verdict.txt", "w", stdout);
			cout << "Input:\n";
			write_file(NAME + ".inp");

			cout << "Output:\n";
			write_file(NAME + ".out");

			cout << "Expected output:\n";
			write_file(NAME + ".ans");

            return 0;
        }

        cout << "Test " << iTest << ": " << "ACCEPTED" << "\n";
    }
    return 0;
}

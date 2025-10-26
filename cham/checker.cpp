#include <bits/stdc++.h>
using namespace std;
// Tên chương trình
const string NAME = "tem";
const string MAIN = "main.exe";
const string TEST = "test.exe";
// Số test kiểm tra
const int NTEST = 10;

mt19937_64 rng(chrono::high_resolution_clock::now().time_since_epoch().count());

long long Rand(long long l, long long h) {
	return uniform_int_distribution<long long>(l, h)(rng);
}

int main()
{
    srand(time(NULL));
    for (int iTest = 1; iTest <= 1000; iTest++)
    {
        ofstream inp((NAME  + ".inp").c_str());
	
		int n = Rand(1, 30);
		inp << n << '\n';

		for(int i = 0; i < n; ++i){
			int x = Rand(0, 10);
			cout << (1 << x) << ' ';
		}

        inp.close();
        system((MAIN).c_str());

		// Checker
		
		ifstream out(((NAME + ".out").c_str()));
		int res;
		out >> res;

		set<int> st;		
		for(int i: a)
			st.insert(i);
		for(int i = 0; i < res; ++i){
			int extra = 1;
			vector<int> b = a;
			for(int j = n - 1; ~j; --j){
				int x = b[j];
				b[j] = (x + extra) % p;	
				extra = (x + extra) / p;
			}	
			if(extra) b.push_back(extra);
			for(int j: b)
				st.insert(j);
			a = b;
		}

		if(st.size() == p){
        	cout << "Test " << iTest << ": CORRECT!\n";
		}else{
			cout << "Test " << iTest << ": WRONG!\n";
			return 0;
		}

    }
    return 0;
}

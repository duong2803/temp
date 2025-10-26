#include<bits/stdc++.h>
using namespace std;
 
#ifdef LOCAL
#include<debug.h>
#else
#define debug(...) 28
#define write_output(...) 03
#define eprintf(...) 2003
#define endl '\n'
#endif
 
#define int long long

const int mxN = 25;
int s[mxN], p[mxN], e[mxN], a[mxN];

void sieunhan283(){
	int n;
	cin >> n;

	for(int i = 0; i < n; ++i){
		cin >> s[i] >> p[i] >> e[i] >> a[i];
	}

	int res = 0;
	for(int mask = 1; mask < (1 << n); ++mask){
		int last = 0;
		int cur = 0;
		bool f = true;
		for(int i = 0; i < n; ++i){
			cur += s[i] - last;
			if((1 << i) & mask){
				if(a[i] > cur){
					f = false;
					break;
				}
				cur -= a[i];
				last = p[i];	
			}else
				last = e[i];
		}

		if(f)
			res = max(res, (int) __builtin_popcountll(mask));
	}
	cout << res << endl;
}
 
signed main(){
freopen("tem.inp", "r", stdin);
freopen("tem.ans", "w", stdout);
 
	ios_base::sync_with_stdio(false);
	cin.tie(0);
	
	int test = 1;
	//cin >> test;
 
	for(int itest = 1; itest <= test; ++itest){
		//eprintf("------- Case %d -------\n", itest);
		sieunhan283();
		//eprintf("----------------------\n");
	}
	//eprintf("Output:\n");
	//write_output();	
 
	return 0;
}


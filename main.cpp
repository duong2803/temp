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
 
// #define int long long
 
void sieunhan283(){

}
 
signed main(){
 
	ios_base::sync_with_stdio(false);
	cin.tie(0);
	
	int test = 1;
	cin >> test;
 
	for(int itest = 1; itest <= test; ++itest){
		eprintf("------- Case %d -------\n", itest);
		sieunhan283();
		eprintf("----------------------\n");
	}
	eprintf("Output:\n");
	write_output();	
 
	return 0;
}

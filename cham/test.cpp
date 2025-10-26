#include <bits/stdc++.h>
#define int long long
#define FOR(i, a, b) for (int i = (a); i <= (b); i++)
#define FOD(i, a, b) for (int i = (a); i >= (b); i--)
#define bit(x, y) ((x) >> (y)) & 1
#define pb push_back
#define ll long long
#define ii pair<int, int>
#define f first
#define s second
#define M 1000000007
using namespace std;
const int N = 2e3 + 5;
void Inp()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
	/*
    if (fopen(".inp", "r"))
    {
        freopen(".inp", "r", stdin);
        freopen(".out", "w", stdout);
    }
	*/
freopen("tem.inp", "r", stdin);
freopen("tem.out", "w", stdout);

}
int n, s[N], p[N], e[N], a[N];
int F[N], MAX[N];
void solve()
{
    cin >> n;
    FOR(i, 1, n)
    {
        cin >> s[i] >> p[i] >> e[i] >> a[i];
        F[i] = F[i - 1] + s[i] - e[i - 1];
        //cout << "i = " << i << " F[i] = " << F[i] << '\n';
    }
    FOR(i, 1, n)
    {
        MAX[i] = -1e18;
    }
    FOR(i, 1, n)
    {
        //FOR(j, 1, i - 1) cout << "i = " << i << " j = " << j << " MAX[j] = " << MAX[j] << '\n';
        FOD(j, i, 2)
        if (F[i] + MAX[j - 1] >= a[i]) 
            if (i < n)
                MAX[j] = max(MAX[j], s[i + 1] - p[i] + F[i] + MAX[j - 1] - a[i] - F[i + 1]);
            else 
                MAX[j] = max(MAX[j], F[i] + MAX[j - 1] - a[i]);
        if (F[i] >= a[i])
            if (i < n)
                MAX[1] = max(MAX[1], F[i] - a[i] + s[i + 1] - p[i] - F[i + 1]);
            else 
                MAX[1] = max(MAX[1], F[i] - a[i]);
    }
    int ans = 0;
    FOR(i, 1, n)
    if (MAX[i] >= 0)
        ans = max(ans, i);
    cout << ans;
}
signed main()
{
    Inp();
    int Case = 1;
    // cin >> Case;
    while (Case--)
        solve();
    return 0;
}

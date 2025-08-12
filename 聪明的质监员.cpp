#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <algorithm>
using namespace std;
#define int long long
int n, m, s;
int w[200005],v[200005];
int Prew[200005];
int Prev[200005];
int maxw = 0;
int l[200005], r[200005];
int cal(int x)
{
	int ans = 0;
	for (int i = 1; i <= n; i++)
	{
		Prew[i] = Prew[i - 1] + (w[i] >= x ? 1 : 0);
		Prev[i] = Prev[i - 1] + (w[i] >= x ? v[i] : 0);
	}
	for (int i = 1; i <= m; i++)
	{
		int w1 = Prew[r[i]] - Prew[l[i] - 1];
		int v1 = Prev[r[i]] - Prev[l[i] - 1];
		ans += w1 * v1;
	}
	return ans;
}


signed main()
{
	scanf("%lld%lld%lld", &n, &m, &s);
	for (int i = 1; i <= n; i++)
	{
		scanf("%lld%lld", &w[i], &v[i]);
		maxw = max(maxw, w[i]);
	}
	for(int i = 1; i <= m; i++)
	{
		scanf("%lld%lld", &l[i], &r[i]);
	}
	int l = 0, r = maxw;
	int mind = 1e20; // Initialize to a large value
	while (l <=r)
	{
		int mid = (l + r) / 2;
		int y = cal(mid);
		 mind = min(mind, abs(y - s));
		if (y == s) { cout << 0 << endl; return 0; }
		else if (y > s) l = mid+1;
		else r = mid-1;
	}
	//若写的是l<r最后还要比较l一次
	cout << mind << endl;
	return 0;
}
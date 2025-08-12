#include <iostream>
#include <algorithm>
#include <cstring>
using namespace std;
#define int long long
int n, m;
int r[1000005];
int d[1000005], s[1000005], t[1000005];
int diff[1000005];
int pre[1000005];
// 二分订单数量：如果前一份订单不满足，之后所有订单都不用考虑，如果后一份订单满足，之前所有订单满足

bool check(int x)
{
	memset(diff, 0, sizeof(diff));
	for (int i = 1; i <= x; i++)
	{
				diff[s[i]] += d[i];
				diff[t[i] + 1] -= d[i];
	}
	for (int i = 1; i <= n; i++)
	{
		pre[i] = pre[i - 1] + diff[i];
				if (pre[i] > r[i])
		{
			return false;
				}
	}
	return true;
}

signed main()
{
	cin >> n >> m;
	for (int i = 1; i <= n; i++)
	{
		cin >> r[i];
	}
	for (int i = 1; i <= m; i++)
		cin >> d[i] >> s[i] >> t[i];
	int begin = 1, end = m;
	if (check(m)) {
		cout << 0 << endl; return 0;
	}
	while (begin < end)
	{
		int mid = (begin + end) / 2;
		if(check(mid)) begin = mid + 1;
		else end = mid;
	}
	cout << "-1" << endl << begin << endl;
	return 0;
} 
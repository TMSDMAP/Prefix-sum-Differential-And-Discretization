#include <iostream>
#include <algorithm>
using namespace std;
#define int long long
int n;
int a[20005], b[20005];
signed main() {
	cin >> n;
	for (int i = 0; i < n; i++)
	{
		cin >> a[i];
		cin >> b[i];
	}
	sort(a, a + n);
	sort(b, b + n); //始终都排序，覆盖的区域不变！
	int ans = 0;
	for (int i = 0; i < n; i++)
	{
		ans += b[i] - a[i];
		if (i + 1 < n)
		{
			if(b[i]>a[i+1])
				ans -= b[i] - a[i + 1];
		}
	}
	cout << ans << endl;
	return 0;
}

#include <iostream>
#include <algorithm>
using namespace std;
int ans[10005];
int l1 = 0x7f7f7f7f, r1 = -0x7f7f7f7f;
int main()
{
	int l, r, h;
	while (cin >> l >> h >> r)
	{
		l1 = min(l1, l);
		r1 = max(r1, r);
		for(int i = l;i<r;i++)
			ans[i] = max(ans[i], h); //这里i是第i个区间的起点,ans[i]是这一段的高度
	}
	for (int i = l1; i < r1; i++)
	{
		if (ans[i] != ans[i - 1]) {
				 cout << i << " " << ans[i] << " ";
		}
	}
	cout << r1 << " 0" << endl;
	return 0;
}

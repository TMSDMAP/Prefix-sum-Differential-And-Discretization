#include <iostream>
#include <cmath>
#include <algorithm>
using namespace std;

int n;
typedef long long ll;
ll a[100005];
ll c,p,q;
int main()
{
	cin >> n;
	for (int i = 1; i <= n; i++)
	{
		cin >> a[i];
	}
	for (int i = 2; i <= n; i++)
	{
		c = a[i] - a[i - 1];
		if (c > 0) p += c;
		else if (c < 0) q -= c;
	}
	ll ans1 = max(p, q);
	ll ans2 = abs(p - q) + 1;//还有自己
	cout << ans1 << endl;
	cout << ans2 << endl;
	return 0;
}
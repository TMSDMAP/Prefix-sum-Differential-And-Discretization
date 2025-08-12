#include <iostream>
#include <unordered_map>
#include <algorithm>
using namespace std;
typedef long long ll;
int N;
struct Cow
{
	ll x, id;
};
unordered_map<ll, ll> m;
unordered_map<ll, ll> m1;
Cow c[50005];
bool cmp(Cow a, Cow b)
{
	return a.x < b.x;
}
int main()
{
	cin >> N;
	for (int i = 0; i < N; i++)
	{
		cin >> c[i].x >> c[i].id;
		m1[c[i].id]++;
	}
	ll sum = m1.size();
	//cout << sum << endl;
	sort(c, c + N, cmp);
	ll cur = 0;
	ll res = 0x7f7f7f7f;
	int l = 0;
	for (int j = 0; j < N; j++)
	{
		ll id = c[j].id;
		if (m[id] == 0) cur++;
		m[id]++;
		while (cur == sum) {
			ll cost = c[j].x - c[l].x;
			if (cost < res) res = cost;
			ll id1 = c[l].id;
			m[id1]--;
			if (m[id1] == 0) cur--;
			l++;
		}
	} //注意双指针而不是嵌套循环,(滑动窗口)
	/*
	在窗口有效的前提下（包含所有品种），
	通过不断右移左指针来缩小窗口，每次缩小后都检查是否仍有效。
	如果有效，就更新最小成本；如果无效（某个品种被彻底移出），
	就停止收缩，等待右指针继续扩展窗口。
	*/
	cout << res << endl;
	return 0;
}

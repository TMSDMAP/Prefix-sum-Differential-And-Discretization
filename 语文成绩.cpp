#include <iostream>
#include <algorithm>
using namespace std;
int n, p;
int a[5000005];
int b[5000005];
int main() {
	int m = 1e9;
	cin >> n >> p;
	for (int i = 1; i <= n; i++)
	{
		cin >> a[i];
		b[i] = a[i] - a[i - 1];
	}  //以第一个为标准，计算每个位置的变化量
	while (p--)
	{
		int x, y, z;
		cin >> x >> y >> z;
		b[x] += z; //从x位置开始增加z
		b[y + 1] -= z; //从y+1位置开始减少z
	}
	for (int i = 1; i <= n; i++)
	{
		b[i] += b[i - 1]; //前缀和，计算每个位置的实际值
		m = min(m, b[i]); //寻找最小值
	}
	cout << m << endl;
	return 0;
}
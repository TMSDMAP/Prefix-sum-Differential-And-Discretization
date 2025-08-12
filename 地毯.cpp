#include <iostream>
using namespace std;
#define	MAXN 1010
int n, m, X1, Y1, X2, Y2;
int a[MAXN][MAXN];

int main() {
	cin >> n >> m;
	for (int j = 1; j <= m; j++) {
		cin >> X1 >> Y1 >> X2 >> Y2;
		a[X1][Y1]++;
		a[X1][Y2 + 1]--;
		a[X2 + 1][Y1]--;
		a[X2 + 1][Y2 + 1]++; //用 4 个点的操作标记一个矩形区域的 “覆盖 + 1”
	}
	for (int i = 1; i <= n; i++)
	{
		for (int j = 1; j <= n; j++)
		{
			a[i][j] += a[i - 1][j] + a[i][j - 1] - a[i - 1][j - 1];
			cout << a[i][j] << " ";
		}
		cout << endl;
	}
	return 0;
}
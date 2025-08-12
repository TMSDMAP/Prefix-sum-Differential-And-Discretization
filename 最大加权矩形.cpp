#include <iostream>
#include <algorithm>
using namespace std;
int n;
int a[125][125];
int dp[125][125];

int main()
{
	cin >> n;
	for (int i = 1; i <= n; i++)
		for (int j = 1; j <= n; j++)
			cin >> a[i][j];
	int m = -1e7;
	for(int i = 1;i<=n;i++)
		for (int j = 1; j <= n; j++)
		{
			dp[i][j] = dp[i - 1][j] + dp[i][j - 1] - dp[i - 1][j - 1] + a[i][j];
		}
	for(int i = 1;i<=n;i++)
		for(int j = 1;j<=n;j++)
			for(int k = i;k<=n;k++)
				for (int l = j; l <= n; l++)
				{
					m = max(m, dp[k][l] - dp[i - 1][l] - dp[k][j - 1] + dp[i - 1][j - 1]);
				} //枚举所有可能的子矩形（以(i,j)为左上角、(k,l)为右下角）
	cout << m << endl;
	return 0;
}


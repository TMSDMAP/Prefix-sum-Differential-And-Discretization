#include <iostream>
#include <algorithm>
using namespace std;
int map[1005][1005];
int s[1005][1005];
int n, m, c;
int main()
{
	cin >> n >> m >> c;
	for (int i = 1; i <=n; i++)
		for (int j = 1; j <=m; j++)
			cin >> map[i][j];
	for(int i = 1;i<=n;i++)
		for(int j = 1;j<=m;j++)
			s[i][j] = s[i - 1][j] + s[i][j - 1] + map[i][j] - s[i - 1][j - 1];
	int Max = -1e9;
	int Maxi = 0;
	int Maxj = 0;
	for(int i = 1;i<=n-c+1;i++)
		for (int j = 1; j <= m - c + 1; j++)
		{
			int l = s[i + c - 1][j + c - 1] - s[i - 1][j + c - 1] - s[i + c - 1][j - 1] + s[i - 1][j - 1];
			if (l > Max)
			{
				Max = l;
				Maxi = i;
				Maxj = j;
			}
		}
	cout << Maxi << " " << Maxj << endl;
	return 0;
}

#include <iostream>
using namespace std;
//用卡Ci+k*Bi,不用卡k*Ai;
typedef long long ll;
int N, M;
ll A[100005], B[100005], C[100005];
ll d[100005], p[100005],cnt[100005];
int main()
{
	cin >> N >> M;
	for (int i = 1; i <= M; i++)
	{
		cin >> p[i];
	}
	for (int i = 1; i <= M - 1; i++)
	{
		int l = min(p[i], p[i + 1]);
		int r = max(p[i], p[i + 1]);
		d[l] += 1;
		d[r] -= 1;
	}
	for (int i = 1; i <= N-1; i++)
		cnt[i] = cnt[i - 1] + d[i]; //第i段铁路经过次数,N个顶点
	for(int i = 1;i<=N-1;i++)
		cin >> A[i] >> B[i] >> C[i]; //Ai, Bi, Ci
	ll  sum = 0;
	for (int i = 1; i <= N - 1; i++)
	{
		sum += min(A[i] * cnt[i], C[i] + B[i] * cnt[i]);
	}
	cout << sum << endl;
	return 0;
}
#include <iostream>
#include <algorithm>
#include <cstring>
using namespace std;
int N,K;
int c[5005],b[5005];
// 贪心+枚举+差分
bool check()
{
	for(int i = 0; i < N; i++)
	{
		if (c[i] == 0) return false;
	}
	return true;
}

int main()
{
	cin >> N;
	for (int i = 1; i <= N; i++)
	{
		char c1;
		cin >> c1;
		if (c1 == 'F') c[i] = 1;
		else c[i] = 0;
	}
	int minm = 5005;
	int mink = 5005;
	/*for (int k = 1;; k++)
	{
		int cnt = 0;
		int flag = 0;
		for (int i = 0; i < N; i++)
		{
			if (c[i] == 1) continue;
			else
			{
				cnt++;
				for (int j = i; j < i + k; j++)
				{
					if (j >= N) { flag = 1; break; }
					if (c[j] == 1) c[j] = 0;
					else c[j] = 1;
				}
			}
			if (flag) break;
		}
		minm = min(minm, cnt);
		if (check()) {
			mink = k;
			break;
		}
	}*/
	//贪心思想：从左到右遍历，每遇到一头朝后的牛就以当前位置为起点翻转k头牛
	//直接翻转复杂度为O(N^3)，差分可以降为O(N^2)
	for (int k = 1; k <= N; k++)  //枚举k，为翻转长度
	{
		memset(b, 0, sizeof b);		//差分数组，记录每个位置是否是翻转的起点
		bool b1 = 0, flag = 1; int cnt = 0;//当前位置的 "累计翻转状态"（0 表示未受翻转影响或受偶数次翻转，1 表示受奇数次翻转影响）
		for (int i = 1; i <= N; i++) {
			b1 ^= b[i]; //更新当前位置的累计翻转状态
			if (!(c[i] ^ b1)) { //c[i]=1&&b1 = 1 时表明当前位置翻转成0，0，0表示翻转偶数次
				if(i+k-1>N){
					flag = 0;
					break;
				}
				b1 ^= 1; //翻转当前位置,在纸上画画，比较难理解
				b[i + k] ^= 1;  //标记翻转终点
				++cnt;
			}
		}
		if (flag) {
			if (cnt < minm) //如果flag为1且翻转次数更少
			{
				minm = cnt;
				mink = k;
		} }
	}



	cout << mink << " " << minm << endl;
	return 0;
}

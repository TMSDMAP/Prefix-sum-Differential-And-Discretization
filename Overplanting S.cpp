#include <iostream>
#include <cmath>
#include <vector>
#include <algorithm>
#include <map>
using namespace std;
int N;

struct Sq {
	int x1, y1, x2, y2;
};

int main()
{
	cin >> N;
	vector<Sq> sqs(N); //离散化步骤：收集坐标，排序去重，建立映射
	vector<int> xs, ys;
	for (int i = 0; i < N; i++) {
		cin >> sqs[i].x1 >> sqs[i].y1 >> sqs[i].x2 >> sqs[i].y2;
		xs.push_back(sqs[i].x1);
		xs.push_back(sqs[i].x2);
		ys.push_back(sqs[i].y1);
		ys.push_back(sqs[i].y2);
	}
	sort(xs.begin(), xs.end());
	xs.erase(unique(xs.begin(), xs.end()), xs.end());
	sort(ys.begin(), ys.end());
	ys.erase(unique(ys.begin(), ys.end()), ys.end());
	map<int, int> x_id, y_id;
	for (int i = 0; i < xs.size(); i++) {
		x_id[xs[i]] = i;
	}
	for (int i = 0; i < ys.size(); i++) {
		y_id[ys[i]] = i;
	}
	vector<vector<int>> diff(xs.size(), vector<int>(ys.size(), 0));
	for (auto& sq : sqs) {
		int x1 = x_id[sq.x1], x2 = x_id[sq.x2];
		int y1 = y_id[sq.y1], y2 = y_id[sq.y2];
		if (x1 >= x2 || y1 <= y2) continue; // 跳过无效矩形
		diff[x1][y2]++;
		diff[x2][y2]--;
		diff[x1][y1]--;
		diff[x2][y1]++;  //注意y轴朝上，而不是朝下,每一个坐标是一个点，不是一个方块
	}

	for(int i = 0;i<xs.size();++i)
		for(int j = 1;j<ys.size();++j)
			diff[i][j] += diff[i][j - 1]; //按行累加
	for(int i = 1;i<xs.size();++i)
		for(int j = 0;j<ys.size();++j)
			diff[i][j] += diff[i - 1][j];  //按列累加，最终得到前缀和
	long long ans = 0;
	for (int i = 0; i < xs.size() - 1; ++i) {
		for (int j = 0; j < ys.size() - 1; ++j) {
			if(diff[i][j]>0)
				ans += 1LL * (xs[i + 1] - xs[i]) * (ys[j + 1] - ys[j]);
		}  //计算面积
	}
	cout << ans << endl;
	return 0;
}

//扫描线做法(扫描线板子题)
/*
把所有矩形“切”成很多条竖直的线段（每个矩形的左边和右边）。
用一条“扫描线”从左到右扫过整个平面。
每遇到一个矩形的左边，就把这个矩形“加入”当前被覆盖的区间；遇到右边就“移除”。
每次扫描线移动时，计算当前被覆盖的总高度，乘以扫描线移动的距离，就是这一段的面积
*/

#include <iostream>
#include <cstring>
#include <cmath>
#include <algorithm>
#define maxn 1010
using namespace std;

typedef long long ll;
ll n, x[maxn], y[maxn], x2[maxn], y2[maxn], side[2 * maxn];
//x[i],y[i]为第i个矩形左上角坐标，x2[i],y2[i]为右下角坐标
//side[]存储所有矩形的左右边界x坐标
//arr[]存储当前扫描线覆盖的矩形编号
int arr[maxn];
ll ans;
bool cmp(int a, int b) {
	return y[a] > y[b];
}

int main() {
	cin >> n;
	for (int i = 0; i < n; i++) {
		cin >> x[i] >> y[i] >> x2[i] >> y2[i];
		side[2 * i] = x[i];
		side[2 * i + 1] = x2[i];
		//把所有矩形的左右边界x坐标存入side[]
	}
	sort(side, side + 2 * n); //对side[]排序，为后续扫描线做准备
	ans = 0;
	//计算每一对相邻竖线(x边界)之间的面积，然后累加起来
	for (int i = 1; i < 2 * n; i++) //枚举每一对相邻的x边界
	{
		if (side[i - 1] == side[i]) continue; //去重,如果两个x相等
		int m = 0;
		for (int j = 0; j < n; j++)
		{
			if (x[j] <= side[i - 1] && side[i] <= x2[j]) arr[m++] = j; //找出当前扫描线覆盖的矩形
		}
		sort(arr, arr + m, cmp); //按y从大到小排序
		ll h = y[arr[0]], d = y2[arr[0]], w = side[i] - side[i - 1];
		for (int j = 1; j < m; j++)
		{
			int temp = arr[j]; // temp为当前矩形的编号
			if (y[temp] > d)
			{
				ans += (h - y[temp]) * w; //如果当前矩形的上边界大于d，则计算面积
				h = y[temp];  // 更新当前高度,维护上边界
			}
			else
			{
				ans += (h - d) * w; //如果当前矩形的上边界小于等于d，则计算面积
				h = y[temp]; // 更新当前高度，最好自己画个图
			}
			if (y2[temp] < d) d = y2[temp]; // 更新下边界
		}
		ans += (h - d) * w; //加上最下边的矩形面积
	}
	cout << ans << endl;
}
#include <iostream>
using namespace std;
int n;
int a[100005];
long long pre[100005];
int m;
int main() {
	cin >> n;
	for (int i = 1; i <= n; ++i) {
		cin >> a[i];
		pre[i] = pre[i - 1] + a[i];
	}
	cin >> m;
	while (m--) {
		int l, r;
		cin >> l >> r;
		cout << pre[r] - pre[l - 1] << endl;
	}
	return 0;
}
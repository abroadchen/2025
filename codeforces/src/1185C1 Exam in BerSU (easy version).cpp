//
// Created by Psy.C on 2026/12/19.
//

/**
真正学会的起点..
n：总数；m：和的上限。
a[N]：存已经读入的所有数。
sum：当前已读所有数的总和
每读入一个数，放进 a[i]，并把它加进 sum
当前前缀和仍 ≤ m，一个都不用删，输出 0，进入下一个位置。
s = sum：用副本 s 模拟删除过程（不改变真正的 sum）。
sort(a+1, a+i)：把前 i 个数升序排序。
while (m < s)：只要和还超限：
a[i-num-1]：取当前最大的那个（升序后最右的元素）。
第一次 num=0 时取 a[i-1]（第 i 大的，即最大）；
第二次取 a[i-2]（次大），依次往前。
s -= 该最大值 → 模拟"删掉这个最大数"。
num++ 计数。
循环结束后，num 就是最少要删的个数，输出
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

constexpr int N = 10010;
int n, m, a[N], sum;
int main() {
    fast;
    cin >> n >> m;
    for (int i = 1, x; i <= n; i++) {
        cin >> x; a[i] = x; sum += a[i];
        if (sum <= m) { cout << "0 "; continue; }
        int num = 0, s = sum;
        sort(a+1,a+i);
        while (m < s) { s -= a[i-num-1]; num++; }
        cout << num << ' ';
    }
    return 0;
}
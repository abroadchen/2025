//
// Created by Psy.C on 2026/12/13.
//

/**
真正学会的起点..
a[] 是标号数组,cnt 是标号计数器（从 0 开始递增）
i=2 时 a[2]==0 → cnt=1,把 2 的所有倍数 2,4,6,... 标成 1;
i=3 时 a[3]==0（3 没被 2 标到）→ cnt=2,把 3 的倍数 3,6,9,... 标成 2（覆盖之前的值）;
i=4 时 a[4] 已是 1,跳过;
i=5 时 a[5]==0 → cnt=3,标 5 的倍数 5,10,15,...;
以此类推。
关键点:一个数 x 会被它的每个质因子都"覆盖标号"一遍,而最后赋值的是它最大的质因子（因为循环 i 从小到大,越大的质因子越晚执行,所以最终 a[x] = x 的最大质因子的标号）
cnt 是对"从小到大第一次出现的质数"编号;
a[x] = x 的最大质因数在该编号体系下的序号
对 2..n 每个数输出其标号。
注意:数组在全局默认初始化为 0,a[0]、a[1] 略过不输出（从 2 开始）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

constexpr int N = 2e6+10;
int n, a[N], cnt;
int main() {
    fast;
    cin >> n;
    for (int i = 2; i <= n; i++) if (a[i] == 0) {
        cnt++;
        for (int j = i; j <= n; j += i) a[j] = cnt;
    }
    for (int i = 2; i <= n; i++) cout << a[i] << ' ';
    return 0;
}
//
// Created by Psy.C on 2026/12/10.
//

/**
真正学会的起点..
n：数组长度；a[]：数组；st：当前序列末尾值（单调性下界）；str：取法记录（L/R 序列）
i 指向最左未取元素，j 指向最右未取元素，只要 i<=j 就继续
两端都 >= st（都能合法接到已取序列之后）时：
取更小的那个（维护非递减，取小的更优）。
若 a[i] <= a[j]，取左端：st=a[i]，i++，记为 'L'。
否则取右端：st=a[j]，j--，记为 'R'。
左端 a[i]>=st 能取、右端 a[j]<st 不能取 → 只能取左端 'L'
右端能取、左端不能取 → 取右端 'R'。
两端都 < st 取不动 → 退出循环。
第一行输出取的个数（str 的长度）。
第二行输出取法字符串（L/R 序列）。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=n; i++)
using namespace std;

constexpr int N = 2e5+10;
int n, a[N], st;
string str;
int main() {
    fast;
    cin >> n;
    rep(i,n) cin >> a[i];
    int i = 1, j = n;
    while (i <= j) {
        if (a[i] >= st && a[j] >= st) {
            if (a[i] <= a[j]) { st = a[i]; i++; str += 'L'; }
            else { st = a[j]; j--; str += 'R'; }
        }
        else if (a[i] >= st && a[j] < st) { st = a[i]; i++; str += 'L'; }
        else if (a[i] < st && a[j] >= st) { st = a[j]; j--; str += 'R'; }
        else if ((a[i] < st && a[j] < st) || i > j) break;
    }
    cout << str.size() << '\n';
    cout << str << '\n';
    return 0;
}
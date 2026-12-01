//
// Created by Psy.C on 2026/12/1.
//

/**
真正学会的起点..
x 取最后一个元素 a[n-1] 作为"基准值"。
p 初始为 n-2（倒数第二个位置）。
从 n-2 往前倒序遍历：
一旦发现某个位置 i 的元素不等于基准值 x，就用 p = i 记下这个位置并立即跳出循环。
也就是说：从后往前找第一个与末尾元素不同的数
输出 p+1（转为1-based下标）
若整个数组所有元素都等于 a[n-1]（全相同），那么循环一次都不会进入 if，p 保持 n-2，输出 n-1
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

constexpr int N = 2e5+5;
int n, a[N];
int main() {
    fast;
    cin >> n;
    for (int i = 0; i < n; i++) cin >> a[i];
    int x = a[n-1], p = n-2;
    for (int i = n-2; i >= 0; i--)
        if (x != a[i]) { p = i; break; }
    cout << p+1 << '\n';
    return 0;
}
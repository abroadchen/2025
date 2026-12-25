//
// Created by Psy.C on 2026/12/25.
//

/**
真正学会的起点..
r 记录当前遇到的最大值，t 记录这个最大值最后出现的位置（若并列，取靠后的那个）
在内层跳过下标 t，找出次大值 r
输出 = max(0, min(n-2, 次大值-1))。
r-1：次大值自身代表某种"可容纳量"上限（比如 arrr、范围等），-1 是因为要和别的东西配。
n-2：总量减去固定占用的 2 个位置后剩余的量。
取 min，再与 0 取 max（防止负数、保证非负）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

constexpr int N = 1e5+5;
int T, n, a[N];
int main() {
    fast;
    cin >> T;
    while(T--) {
        cin >> n;
        int i = 1, r = -1, t = 0;
        while (i <= n) {
            cin >> a[i];
            if (r < a[i]) { r = a[i]; t = i; }
            i++;
        }
        i = 1; r = -1;
        while (i <= n) {
            if (r < a[i] && i != t) r = a[i];
            i++;
        }
        cout << max(0,min(n-2,r-1)) << '\n';
    }
    return 0;
}
//
// Created by Psy.C on 2026/12/21.
//

/**
真正学会的起点..
对任意一个子串 sub 和模式 b，设：
cnt = b 中 1 的个数
tot = sub 中 1 的个数
汉明距离（不同的位数）的奇偶性与 (cnt + tot) 的奇偶性一致，理由是：
对应位置 (a_i, b_i) 的四种组合中：
0-0：都贡献 0 个 1，但相同（不增加距离）
1-1：贡献 2 个 1（偶数），相同
0-1：贡献 1 个 1（奇数），不同
1-0：贡献 1 个 1（奇数），不同
可见"不同位"恰好和"1 的总个数为奇数个"一一对应。所以：
汉明距离为偶数<=>(cnt+tot)为偶数
代码里的 if (!((cnt+tot)&1)) ans++; 正是判断这个条件成立
tot 始终维护当前长度 m 窗口内的 1 个数。
每次窗口右移一格：左边 a[i-m] 移出、右边 a[i] 移入，用两条 if 更新 tot（O(1) 更新，无需重新统计）。
每个滑动到的子串都检查一次 (cnt+tot) 奇偶性，成立则 ans++。
这样总共只需 O(n) 扫描，避免了每次 O(m) 重新比较
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
using namespace std;

constexpr int N = 1e6+10;
char a[N], b[N];
int main() {
    fast;
    scanf("%s%s", a+1, b+1);
    int n = strlen(a+1), m = strlen(b+1), cnt = 0;
    rep(i,m) cnt += b[i] == '1';
    int tot = 0;
    rep(i,m) tot += a[i] == '1';
    int ans = 0;
    if (!((cnt+tot)&1)) ans++;
    for (int i = m+1; i <= n; i++) {
        if (a[i-m] == '1') tot--;
        if (a[i] == '1') tot++;
        if (!((cnt+tot)&1)) ans++;
    }
    cout << ans << '\n';
    return 0;
}
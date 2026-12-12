//
// Created by Psy.C on 2026/12/12.
//

/**
真正学会的起点..
a 是来源数组,b 是目标顺序。
p[x] 记录 数值 x 在数组 b 中的位置(1-based)。这是后面所有判断的基础。
注意第一遍把 p 初始化为 0,第二遍写入真实下标。
p[i]:数值 i 在目标数组 b 中的位置;
i:数值 i 本身(它应该在的位置序号);
p[i] - i + 1:即"数值 i 的 b 中位置"相对"它应该位置"的偏移/差距(加上 1 是因为位置是 1-based);
再 + n:整体加上数组长度 n
以 p[1] 为起点、第 i 个位置
循环从 i=2 开始,只要满足"位置连续递增",就继续 ++i;
一旦某个 i 使 p[i] 不等于 p[1]+i-1(说明这里断了、不再紧挨),++i 不执行,循环退出;
退出后 i-1 就是"以数值 1 为开头、在 b 中位置连成紧挨段"的最后一个连续数值
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (i=1; i<=n; ++i)
using namespace std;

constexpr int N = 2e5+10;

int n, a[N], p[N], b[N], ans;
int main() {
    fast; int i, j;
    cin >> n;
    rep(i,n) { cin >> a[i]; p[a[i]] = 0; }
    rep(i,n) { cin >> b[i]; p[b[i]] = i; }
    if (p[1]) {//若数值 1 在 b 中不是最末尾(p[1] != 0)
        for (i = 2; p[i] == p[1]+i-1; ++i) {}//找出从 i=2 开始,位置连续递增 1 的最长段 [1, i-1]
        if (p[i-1] == n) {//若这个连续段一直排到 b 的末尾
            for (j = i; j <= n && p[j] <= j-i; ++j) {}//j 停在第一个让条件失败的位置,因此从 i 到 j-1 这一段就是"满足条件的最长连续段",长度为 j - i。
            if (j > n) { cout << n-i+1; return 0; }
        }
    }
    rep(i,n) ans = max(ans,p[i]-i+1+n);
    cout << ans;
    return 0;
}
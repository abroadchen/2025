//
// Created by Psy.C on 2026/12/10.
//

/**
真正学会的起点..
区间长度为 1 时返回。
先统计横跨中点的子段，再分别递归左右两半
方向一：最大值来自右半
 枚举右端点 R 递增，维护右半前缀最大值 mr（当前横跨子段的最大值只可能来自右半的 a[R] 或左半）。
L 指针从 mid+1 向左移动：把左边所有小于 mr 的元素加入 set（这是因为若最大值是 mr，则参与成对的左边元素必须小于 mr，否则会把最大值顶掉）。
若 set 中存在 mr - a[R]，则存在元素 x 使 x + a[R] = mr，即这一对以 a[R] 为右端，且它的和等于当前子段最大值 → 找到一个合法子段配对 ans++
方向二：最大值来自左半
对称地，枚举左端点 L 递减，维护左半后缀最大值 ml，把右边所有小于 ml 的元素加入 set，检查 ml - a[L] 是否存在。

*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ll long long
using namespace std;

constexpr int N = 2e5+5;

set<int> s;
int a[N];
ll ans;
void solve(int l, int r) {
    if (l == r) return;
    int mid = (l+r)>>1, L = mid+1, R = mid+1, mr = 0, ml = 0; s.clear();
    for (; R <= r; ++R) {
        mr = max(mr, a[R]);
        while (L > l && a[L-1] < mr) --L, s.insert(a[L]);
        if (s.contains(mr - a[R])) ++ans;
    }
    L = mid, R = mid; s.clear();
    for (; L >= l; --L) {
        ml = max(ml, a[L]);
        while (R < r && a[R+1] < ml) ++R, s.insert(a[R]);
        if (s.contains(ml - a[L])) ++ans;
    }
    solve(l, mid); solve(mid+1, r);
}

int n;
void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    solve(1,n);
    cout << ans << '\n';
}

int main() {
    fast;
    solve();
    return 0;
}
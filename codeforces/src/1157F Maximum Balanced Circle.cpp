//
// Created by Psy.C on 2026/12/10.
//

/**
真正学会的起点..
M=2e5：值域最大值。
f[20][N]：稀疏表，f[i][j] 表示从位置 j 开始长度为 2^i 区间内 b 的最小值
对区间 [l,r]，按长度二进制分解，取出每一段的最值取 min，返回区间内 b 的最小值。
这就是标准的"加法分解式 RMQ"（非 O(1) 但正确）。
读入 n 个数到 a，同时 b[a[i]]++ 统计每个值出现的次数。
排序（虽然主要用频次 b，排序可能是为了后续有序习惯）。
f[0][i]=b[i]：长度为1的区间最小值就是频次本身。
逐层合并：f[i][j] = min(f[i-1][j], f[i-1][j+2^(i-1)])，标准的倍增预处理。
s[i]=s[i-1]+b[i]：频次前缀和，s[R]-s[L-1] = 值域 [L,R] 内元素总个数
对每个 有出现的值 i 作为区间左端点 L=i。
二分找最大的右端点 x，使得区间 [i,x] 内每个值的频次 >= 2（即 qry(i,mid) >= 2）。
若 qry(i,mid) < 2（区间内出现次数小于2的值）→ 缩小右界。
否则可延伸，x=mid，放大右界。
找出的 x 是：从 i 出发能覆盖"每个值都至少出现2次"的最远右端点。
在二分得到的 [i,x] 基础上，尝试把左右端点向外扩一格（扩到下一个存在的值），以拉大区间：
若 b[i]>1（i 的频次大于1）：左右端都能向外扩展（Find远段），L-- 和 R++ 都允许。
若 b[i]==1：只能扩展一侧（优先左扩 L--，否则右扩 R++），保证序列唯一性/正确性。
这是这类题经典的"扩端点"手法：在频次多的情况下两侧都能展，频次为1时有限制。
计算区间 [L,R] 内的元素总个数 s[R]-s[L-1]，若比当前最大值 mx 大，则更新并记录最优区间 id={L,R}。
输出最大值 mx。
构造序列：
前半段：对值域 [L,R] 中每个值 i，输出 b[i]-1 个（即每个值除了要保留的那个），按从小到大排。
后半段：从 R 到 L，每个值输出1个（从大到小），这在值域上反向 → 整体构成一个回文式 / 山峰式对称结构。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for(int i=1;i<=n;i++)
#define int long long
#define ii pair<int,int>
using namespace std;

constexpr int N = 1e6+10, M = 2e5, inf = 11451411;
int f[20][N];
int qry(int l, int r) {
    int len = r-l+1, mn = inf;
    for (int i = 19; ~i; i--)
        if (len>>i&1) { mn = min(mn,f[i][l]); l += 1<<i; }
    return mn;
}

int n, a[N], b[N], s[N], mx;
ii id;
signed main() {
    fast;
    cin >> n;
    rep(i,n) { cin >> a[i]; b[a[i]]++; }
    sort(a+1,a+n+1);
    rep(i,M) f[0][i] = b[i];
    rep(i,19) for (int j = 1; j+(1<<i)-1 <= M; j++)
        f[i][j] = min(f[i-1][j],f[i-1][j+(1<<(i-1))]);
    rep(i,M) s[i] = s[i-1] + b[i];
    rep(i,M) if (b[i]) {
        int l = i, r = M, x = i;
        while (l <= r) {
            int mid = (l+r)>>1;
            if (qry(i,mid) < 2) r = mid-1; else { x = mid; l = mid+1; }
            int L = i, R = x;
            if (b[i] > 1) {
                if (b[L-1] > 0) L--;
                if (b[R+1] > 0) R++;
            } else {
                if (b[L-1] > 0) L--;
                else if (b[R+1] > 0) R++;
            }
            if (mx < s[R]-s[L-1]) { mx = s[R]-s[L-1]; id = {L,R}; }
        }
    }
    cout << mx << '\n';
    for (int i = id.first; i <= id.second; i++) rep(j,b[i]-1) cout << i << ' ';
    for (int i = id.second; i >= id.first; i--) cout << i << ' ';
    cout << '\n';
    return 0;
}
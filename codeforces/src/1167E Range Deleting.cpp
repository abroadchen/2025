//
// Created by Psy.C on 2026/12/12.
//

/**
真正学会的起点..
int n, x;              // n = 序列长度, x = 数值范围(值域1..x)
int mx[N], mn[N];      // 前缀最大值、后缀最小值数组
int l[N], r[N];        // 每个值出现的最左、最右位置
bitset<N> pre, suf;    // 前缀合法标记、后缀合法标记
mx[0]=0、mn[x+1]=n+1：边界哨兵。
pre[0]=1、suf[x+1]=1：空前缀/后缀视为合法。
l[i]=n+1, r[i]=0：因为还没确定位置，先把最左设成极大、最右设成极小
读 n 个数（每个值在 [1,x]）。
对每个值 v，记录它第一次出现位置 l[v]、最后一次出现位置 r[v]。
之后 l[i]、r[i] 就是"值 i 出现的区间 [l,v] "
mx[i]：值 1..i 中最大的 r（最靠右的区间右端）。
mn[i]：值 i..x 中最小的 l（最靠左的区间左端）。
pre[i] 含义：把值 1..i 放在前段、值 i+1..x 放在后段，能否让"前段所有值的位置都在后段所有值的位置的左边"（前段与后段不交叉、可分割）。
pre[i] = true 当且仅当：pre[i-1] 为真，且前 i-1 个值的最右位置 mx[i-1] 小于第 i 个值的最左位置 l[i]。
即：前 i-1 个值整体在值 i 的左侧，可把值域 1..i 作为一个独立前缀块。
suf[i] 含义：对称地，值 i..x 作为后缀块是否合法。
suf[i] = true 当且仅当：suf[i+1] 为真，且值 i 的最右 r[i] 小于值 i+1..x 的最左 mn[i+1]。
即：值 i 在值 i+1..x 整体左侧。
对每个 i（表示把值域切成 前缀块 i + 后缀块）：
要求 pre[i-1] 合法（前 i-1 个值可作为干净前缀）。
用双指针找最小的 p（p ≥ i），使得"后缀从 p 开始"满足条件。
p < i || !suf[p+1] || mx[i-1] >= mn[p+1]：当前 p 不满足 → p 右移（右移时这些条件会逐渐放宽，因为 mx[i-1] 不变、mn[p+1] 随 p 增大而增大）。
一旦找到合法 p，则 p..x 之间所有起点 p' 都合法 → 答案加 x-p+1

① p < i
语义：p 还没推进到 i。
在循环里 i 是已经固定的值域切分前缀点，而合法的后缀起点 p 必须不小于 i（后缀块从 i 之后开始）。p < i 说明 p 太小、还没进入可用范围，必须右移。
② !suf[p+1]
语义：后缀块 [p+1 .. x] 作为一个整体不合法。
suf[p+1] 表示"值 p+1..x 能组成一个干净的后缀块"（即这些值整体排在位置最右侧、互不交叉）。如果它是假的，说明从 p+1 开始的后缀不成立，那从 p 开始也谈不上合法，右移。
③ mx[i-1] >= mn[p+1]
语义：前缀块（值 1..i-1）的最右位置 触碰到了 后缀块（值 p+1..x）的最左位置。
mx[i-1] = 值 1..i-1 中最靠右的出现位置。
mn[p+1] = 值 p+1..x 中最靠左的出现位置。
要让"前缀 + 后缀"两段完全分离（不重叠）‍，必须满足：
前缀的所有位置  都严格在   后缀的所有位置 的左边
即前缀最右位置 < 后缀最左位置：
mx[i-1] < mn[p+1]
反过来，只要 mx[i-1] >= mn[p+1]（前缀最右 ≥ 后缀最左），就说明前段和后段在位置上交叉/重叠了 → 不合法 → p 需要右移（右移会让 mn[p+1] 增大，更可能满足 <，因为后缀起点变大、位置更靠右）。

p >= i                  // p 已在可用范围内
&& suf[p+1]             // 值 p+1..x 能构成干净后缀块
&& mx[i-1] < mn[p+1]    // 前缀(1..i-1)与后缀(p+1..x)位置严格分离
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=n; i++)
#define per(i,n) for (int i=n; i>=1; i--)
#define ll long long
using namespace std;

constexpr int N = 1e6+10;
int n, x, mx[N], mn[N], l[N], r[N];
bitset<N> pre, suf;
ll ans;
int main() {
    fast;
    cin >> n >> x;
    mx[0] = 0, mn[x+1] = n+1, pre[0] = 1, suf[x+1] = 1;
    rep(i,x) l[i] = n+1, r[i] = 0;
    rep(i,n) {
        int v; cin >> v;
        if (i < l[v]) l[v] = i;
        if (i > r[v]) r[v] = i;
    }
    rep(i,x) mx[i] = max(mx[i-1], r[i]);
    per(i,x) mn[i] = min(mn[i+1], l[i]);
    rep(i,x) pre[i] = pre[i-1] && mx[i-1] < l[i];
    per(i,x) suf[i] = suf[i+1] && r[i] < mn[i+1];
    int p = 1;
    rep(i,x) {
        if (!pre[i-1]) break;
        while (p <= x && (p < i || !suf[p+1] || mx[i-1] >= mn[p+1])) p++;
        if (p > x) break;
        ans += x-p+1;
    }
    cout << ans << '\n';
    return 0;
}
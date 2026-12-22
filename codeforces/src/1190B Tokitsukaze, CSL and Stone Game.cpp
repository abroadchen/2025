//
// Created by Psy.C on 2026/12/22.
//

/**
真正学会的起点..
读入 n 堆石子，sum 累加总数。
排序，便于后续找重复和构造必败态
m 数出存在重复的对数（排序后相邻相等计数）。
若重复对数 ≥ 2 → 局面本身不可行（两处一样，无法维持"互不相等"），先手必败 cslnb。这里是因为重复太多，初始就存在至少两对相等，第一步无论如何都会让至少一对仍相等，判定 cslnb
只一种重复时，检查两种必败特殊形：
形 A：某对相等且 a[i-1]+1 == a[i]（即左边已存在"紧挨的连续数"，导致无法通过减 1 化解，形成死锁）→ cslnb。
形 B：重复的那一对值为 0（0 已无法再减，但又要保持不相等 → 无解）→ cslnb
重新定义 m = (1+2+...+n) - n = n(n+1)/2 - n：这是理想"最小合法终局"的剩余石子总量基准（每堆互不相等时的最小分配和）。
sum - m = 可被消耗的总步数（实际石子数减去最小终局基准）。
若 sum - m == 0 → 先手无任何可走步直接输 → cslnb。
若 (sum-m) 为偶数 → 先手会走到奇偶必败态（轮换后先手输）→ cslnb。
否则奇数 → 先手能走到必败位 → 先手胜 sjfnb
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; ++i)
using namespace std;
inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}
constexpr int N = 1e5+5;
int n, a[N], sum, m;
int main() {
    fast;
    n = rd();
    rep(i,n) a[i] = rd(), sum += a[i];
    sort(a+1,a+n+1);
    rep(i,n) if (a[i] == a[i+1]) ++m;
    if (m >= 2) return cout << "cslnb\n", 0;
    if (m == 1) {
        rep(i,n) if ((a[i] == a[i+1] && a[i-1]+1 == a[i] && i != 1) ||
            (a[i] == a[i+1] && a[i] == 0))
            return cout << "cslnb\n", 0;
    }
    m = 0;
    rep(i,n) m += i;
    m -= n;
    if (sum - m == 0) return cout << "cslnb\n", 0;
    if (((sum-m)&1) == 0) return cout << "cslnb\n", 0;
    cout << "sjfnb\n";
    return 0;
}
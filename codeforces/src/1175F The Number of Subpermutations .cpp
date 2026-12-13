//
// Created by Psy.C on 2026/12/13.
//

/**
真正学会的起点..
v[i]：给每个整数 i 一个随机大数；
p[mx] = 1*v[1] ^ 2*v[2] ^ ... ^ mx*v[mx]，即"完美排列 1..mx" 的哈希前缀；
h[i] = a[1]*v[a[1]] ^ ... ^ a[i]*v[a[i]]，即实际数组前 i 项的哈希前缀。
那么子区间 [l,r] 是否为 1..mx 的一组排列（乱序亦可）⇔
h[r] ^ h[l-1] == p[mx]（同值同权异或可抵消，只有恰好含 1..mx 各一次才相等） 判断子区间是否为 1..mx 的排列
排列只含一个 1，t 里有该位置（也可能 push 多次？排列只有一个 1，所以 t.size()==1）。
注意：若排列仅含一个 1，t.size()==1，下方两重 k 循环只跑一次
核心不变式：一个合法"排列子区间"必须满足 【max 元素 = 区间长度】且包含 1 与 mx，乱序排列也 OK。 枚举策略：固定中心为 t[k]（值 1 的位置，任何合法区间必须包含它），向左右扩展：
左扩展：从 1 所在位置的左一格开始向左，每次纳入 a[i]，更新当前区间最大元素 mx。若以 i 为左端、mx 为长度，右端 r = i+mx-1，则整个 [l,r] 长度 = mx（最大值恰好等于长度）且覆盖 1。再用哈希判断是否恰为 1..mx 的排列，是则 ans++。
右扩展：对称地向右扩展，左端 l = i-mx+1，同样判断。
这样每个合法子区间都会且只会以"值1的位置"为中心、在某一侧扩展时被统计到一次。
额外加上 t.size() 个长度为 1 的单独区间 [i,i]（每个 i 会单独贡献），所以总答案 = 统计到的多元素区间 + 单元素区间数量。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,j,k) for(int i=j; i<=k; ++i)
#define int long long
using namespace std;

constexpr int N = 3e5+5;
int n, a[N], v[N], p[N], h[N], ans;
vector<int> t;
signed main() {
    fast;
    cin >> n;
    rep(i,1,n) cin >> a[i];
    rep(i,1,n) v[i] = rand()*rand();
    rep(i,1,n) p[i] = p[i-1]^(i*v[i]);
    rep(i,1,n) h[i] = h[i-1]^(a[i]*v[a[i]]);
    rep(i,1,n) if (a[i] == 1) t.push_back(i);
    rep(k,0,t.size()-1) {
        int mx = 1, L = k==0?1:t[k-1]+1, R = k==t.size()-1?n:t[k+1]-1;
        for (int i = t[k]-1; i >= L; i--) {
            mx = max(mx, a[i]);
            int l = i, r = i+mx-1;
            if (r <= n && r >= t[k] && (h[r]^h[l-1]) == p[mx]) ans++;
        }
        mx = 1;
        rep(i,t[k]+1,R) {
            mx = max(mx,a[i]);
            int l = i-mx+1, r = i;
            if (l >= 1 && l <= t[k] && (h[r]^h[l-1]) == p[mx]) ans++;
        }
    }
    cout << ans + t.size() << '\n';
    return 0;
}
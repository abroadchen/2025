//
// Created by Psy.C on 2026/12/19.
//

/**
真正学会的起点..
p[ch]：字母 ch 在图中出现的所有坐标（按输入顺序 push）。
vis：标记已被更大字母（后扫到的）覆盖的格子
同一字母的所有格子必须落在同一条水平线或同一条竖线上，且这条线是"连续的、中间被更大字母覆盖也行"。
因为 p[ch] 是按读入顺序 push 的（按行、按列扫描，即 rep(i,n) rep(j,m)），并不保证有序。代码取 s = p[ch][0] 为首、e = p[ch][size-1] 为末——这里依赖"同一字母的所有格子都在一条线上"，所以首尾任意两个即能刻画该线的端点。
情况1：水平线（首尾同 x）
先确认所有该字母的格子都在同一条水平线（x 全等于 s.x）。
然后从 s.y 扫到 e.y（首尾的 y 坐标），逐个格检查：
若该列确实有这个字母（命中 p[ch][j].y）→ 通过，j 前进；
若不是该字母 → 检查这一格是否已被更大字母覆盖（vis），否则说明这里是一个空洞、无法用一条横线连通 → 返回 0。
情况2：竖线（首尾同 y）
对称逻辑
情况3：既不同行也不同列
首尾既不同行又不同列 → 这不可能是一条直线（弯折了）→ 不是一笔。
注意：check 依赖 vis——每当一字母通过检查后，会把它所有格子标记为 vis，供更小字母做"间隙合法性"检查（后面能看到顺序是从大到小扫描）
记录每种字母出现位置、字母总数、出现的最大字母 mx。
全空 → 输出 YES 和 0，直接返回。
遍历顺序是从大到小（mx → 'a'）：因为更大字母会覆盖更小字母，所以先处理大字母并把它的格点记为 vis，这样小字母检查"间隙是否被覆盖"时才有依据。
若某个中间字母 p[i].empty()（完全没出现在最终图中，即它被更大的字母完全覆盖）→ 也必须输出它，但用最大字母的一个点 {p[mx][0], p[mx][0]} 作为占位（保证输出连续字母数量）。注意：p[mx][0] 是 mx 字母的第一个点，作为一笔。
否则用 check(i) 验证，若失败直接 NO；通过则记录起终点 (p[i][0], p[i][size-1])，并把这个字母所有格子标记进 vis。
输出 YES、字母数量、以及 逆序（从最小到最大）的各线段起终点，保证字母从 a 开始连续展示
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
#define int long long
using namespace std;

constexpr int N = 200;
struct pt {
    int x, y;
    friend bool operator<(pt a, pt b) {
        return a.x == b.x ? a.y < b.y : a.x < b.x;
    }
};
struct qu { pt p1, p2; };//一条线段的起终点
vector<pt> p[N];//每种字母所有出现位置
map<pt,bool> vis;//某个格是否已被"更大字母"覆盖
bool check(char ch) {
    if (p[ch].size() == 1) return 1;//只有一个点 → 一定是一笔
    pt s = p[ch][0], e = p[ch][p[ch].size()-1];
    int j = 0;
    if (s.x == e.x) {
        for (auto [x, y] : p[ch])
            if (x != s.x) return 0;
        for (int i = s.y; i <= e.y; i++) {
            if (i == p[ch][j].y) j++;
            else if (!vis[{s.x,i}]) return 0;
        }
    } else if (s.y == e.y) {
        for (auto i : p[ch])
            if (i.y != s.y) return 0;
        for (int i = s.x; i <= e.x; i++) {
            if (i == p[ch][j].x) j++;
            else if (!vis[{i,s.y}]) return 0;
        }
    } else return 0;
    return 1;
}

vector<qu> ans;
int sum, n, m;
char mx, c;
void solve() {
    for (int i = 'a'; i <= 'z'; i++) p[i].clear();
    vis.clear(); ans.clear(); sum = 0; mx = 'a';
    cin >> n >> m;
    rep(i,n) rep(j,m) {
        cin >> c;
        if (c != '.') {
            p[c].push_back({i,j});
            sum++;
            mx = max(mx,c);
        }
    }
    if (sum == 0) { cout << "YES\n0\n"; return; }
    for (int i = mx; i >= 'a'; i--) {
        if (p[i].empty()) {
            ans.push_back({p[mx][0],p[mx][0]});
            continue;
        }
        if (!check(i)) { cout << "NO\n"; return; }
        ans.push_back({p[i][0],p[i][p[i].size()-1]});
        for (auto j : p[i]) vis[j] = 1;
    }
    cout << "YES\n";
    cout << ans.size() << '\n';
    for (int i = ans.size()-1; i >= 0; i--)
        cout << ans[i].p1.x << ' ' << ans[i].p1.y << ' ' << ans[i].p2.x << ' ' << ans[i].p2.y << '\n';
}

signed main() {
    fast;
    int T; cin >> T;
    while (T--) solve();
    return 0;
}
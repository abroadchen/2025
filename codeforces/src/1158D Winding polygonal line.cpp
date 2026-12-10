//
// Created by Psy.C on 2026/12/10.
//

/**
真正学会的起点..
cross(i,j,k) = 向量 (j-i) 与 (k-i) 的二维叉积（z 分量）‍。
符号含义：
> 0 → 从 i→j 到 j→k 是左转（逆时针）‍，记为 L。
< 0 → 右转（顺时针）‍，记为 R。
= 0 → 共线
第一个点选x 坐标最小的点（若多个则取第一个遇到的更左者）。作为起始锚点 p[1]。
读入 s[1..n-2]（长度为 n-2，因为最后一点由剩余点决定）。标记起点已访问。
这是双层循环贪心：外层对每个转向 i，在未访问点中挑下一个点；
内层遍历所有未访问点 j，用条件决定是否 p[i+1]=j：
若 p[i+1] 还没定（!p[i+1]）→ 直接取 j；
否则按 s[i] 的方向要求比较：希望 cross(p[i], j, 候选p[i+1]) 与所需方向匹配（L 要 >0，R 要 <0），更新为满足方向的那个 j。
关键是最后这一格的判定：贪心不断把 p[i+1] 更新为"满足转向方向的那个点"。用叉积符号保证 p[i]→p[i+1]→p[i+2] 的转向与 s[i] 一致
输出前 n-1 个访问点的下标。
最后按顺序找到那个未被访问的点作为末点输出并换行。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=(n); i++)
#define ll long long
using namespace std;

constexpr int N = 1e5+10;

inline ll cross(int x1, int y1, int x2, int y2) { return 1ll*x1*y2-1ll*x2*y1; }
int x[N], y[N];
inline ll cross(int i, int j, int k) {
    return cross(x[j]-x[i],y[j]-y[i],x[k]-x[i],y[k]-y[i]);
}
inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}

int p[N];
char s[N];
bool vis[N];
int main() {
    fast;
    int n = rd();
    rep(i,n) {
        x[i] = rd(), y[i] = rd();
        if (!p[1] || x[i] < x[p[1]]) p[1] = i;
    }
    scanf("%s",s+1); vis[p[1]] = 1;
    rep(i,n-2) {
        rep(j,n) {
            if (vis[j]) continue;
            if (!p[i+1] || s[i] == 'L' && cross(p[i],j,p[i+1]) > 0 ||
                s[i] == 'R' && cross(p[i],j,p[i+1]) < 0) p[i+1] = j;
        }
        vis[p[i+1]] = 1;
    }
    rep(i,n-1) cout << p[i] << ' ';
    rep(i,n) if (!vis[i]) cout << i << '\n';
    return 0;
}
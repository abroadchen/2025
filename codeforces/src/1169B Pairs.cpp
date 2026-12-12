//
// Created by Psy.C on 2026/12/12.
//

/**
真正学会的起点..
遍历后续边,找一条 两顶点都既不是 x1 也不是 y1 的边(即这条边无法被 {x1,y1} 覆盖),记为 (x2, y2)。
如果存在这样一条边,那么 S 中除了可能要选 x1/y1 之外,还必须从 x2/y2 里选一个。
这样问题收缩成:在 {x1,y1} 与 {x2,y2} 这最多 4 个候选里选 ≤2 个,能否覆盖所有边。
注意:代码里 x2,y2 会被最后一次满足条件的那条边覆盖,所以 x2,y2 代表"找到的最后一条不合规边"
check(x, y):假设 S = {x, y} (恰好这两个点),逐条检查每条边的两端是否至少有一个 ∈ {x,y}:
若存在一条边,其两顶点 r[i].x 和 r[i].y 都不是 x 也不是 y → 覆盖失败,返回 0;
全部通过 → 返回 1。
由于每一条不合规边 (x2,y2) 的两个端点中必有一个要 ∈ S,同时第一条边 (x1,y1) 也必有一个 ∈ S,所以候选 S 只可能是这 4 个点中取 ≤2 的组合。枚举所有关键配对:
{x1,y2}, {x1,x2}, {x2,y1}, {y1,y2} —— 混合选择;
{x1,y1} —— 只选第一条边两端;
{x2,y2} —— 只选不合规边两端(注意此时第一条边需被这两点覆盖,由 check 判定);
只要其中任一组合能覆盖全部 m 条边,则 "YES";否则 "NO"。
为什么这 6 种足够? 因为若存在可行解 S(|S|≤2),则 S 必含 x1 或 y1,且若某条边不合规,S 必含其两端之一。上面枚举了所有由 {x1,y1} ∪ {x2,y2} 子集构成的候选对,故完备
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

constexpr int N = 3e5+10;
struct node { int x, y; } r[N];

int m;
bool check(int x, int y) {
    for (int i = 0; i < m; i++)
        if (r[i].x != x && r[i].y != y && r[i].x != y && r[i].y != x)
            return 0;
    return 1;
}

int n;
int main() {
    fast;
    cin >> n >> m >> r[0].x >> r[0].y;
    int x1 = r[0].x, y1 = r[0].y, x2, y2;
    for (int i = 1; i < m; i++) {
        cin >> r[i].x >> r[i].y;
        if (r[i].x != x1 && r[i].y != x1 && r[i].x != y1 && r[i].y != y1) {
            x2 = r[i].x; y2 = r[i].y;
        }
    }
    if (check(x1,y2) || check(x1,x2) || check(x2,y1) || check(y1,y2) ||
        check(x1,y1) || check(x2,y2)) cout << "YES\n";
    else cout << "NO\n";
    return 0;
}
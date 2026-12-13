//
// Created by Psy.C on 2026/12/13.
//

/**
真正学会的起点..
head/nxt/to/cnt:链式前向星存图（双向边 ← N<<1）;
sz[x]:子树大小;mx[x]:子树内最大深度;dep[x]:深度;son[x]:重儿子（用于沿重链走）;dx:目标深度
后序遍历,计算子树大小和最大深度;
关键:son[x] 选为"大小最大、且其子树最大深度 ≥ dx"的子节点为目标方向的重儿子。mx[y] >= dx 保证重儿子方向仍可能包含目标节点（目标是同一深度 dx 的某节点）
三种操作:
op=1:距离查询 d x,返回目标节点到 x 的距离（存到 res）;
op=2:儿子查询 s x,返回从 x 走向目标方向时经过的下一节点（存到 res）;
op=3:输出答案 ! x 并退出。
endl 保证刷新输出缓冲区（交互必须及时刷出）
cur 从根开始沿重链（son）一路下探;
用 mp[dep[cur]] 记录"当前深度对应的那个节点"（用于之后逆推）;
当 cur 到达目标深度 dx 时:
问距离 d cur,得到 res（目标相对 cur 的距离）;
若 res==0,cur 就是目标,直接输出;
否则,计算 cur = mp[dx - res/2]:那个"深度 = (dx - res/2)"的节点,是目标在重链上的祖先（因为目标在 cur 下方 res,目标与这个祖先在重链上的中间位置）;
问 s cur 得到目标所在子树的下一节点 res;
若 res 深度已是 dx,则 res 就是目标（因为已经在目标深度）;
否则把 cur=res 重新进入下探，重复。
经典 trick:用 res/2 算出目标与 cur 的 LCA（在重链上）所在深度,从而一次问答就把范围缩小到子树,效率为 O(log n) 量级,询问次数控制在题目限制内
建树;
先问一次 d 1 得到目标深度 dx = res + 1（根深为 1）;
预处理重链等信息后进入交互主循环。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

constexpr int N = 2e5+5;

int sz[N], mx[N], dep[N], head[N], nxt[N<<1], to[N<<1], son[N], dx;
void dfs(int x, int fa) {
    sz[x] = 1; mx[x] = dep[x];
    for (int i = head[x]; i; i = nxt[i]) {
        int y = to[i];
        if (y == fa) continue;
        dep[y] = dep[x] + 1; dfs(y, x);
        sz[x] += sz[y]; mx[x] = max(mx[x], mx[y]);
        if (sz[son[x]] < sz[y] && mx[y] >= dx) son[x] = y;
    }
}

int res;
void qry(int op, int x) {
    if (op == 1) {
        cout << "d " << x << endl;
        cin >> res;
    } else if (op == 2) {
        cout << "s " << x << endl;
        cin >> res;
    } else { cout << "! " << x << endl; exit(0); }
}

int mp[N];
void solve() {
    int cur = 1;
    while (1) {
        if (dep[cur] == dx) {
            qry(1,cur);
            if (res == 0) qry(3,cur);//距离0 => cur就是目标
            cur = mp[dx-res/2];// 沿重链爬到"与目标同一深度"的祖先
            qry(2,cur);//问该节点的儿子方向
            if (dep[res] == dx) qry(3,res);
            cur = res;//下放到儿子
        }
        mp[dep[cur]] = cur;
        cur = son[cur];//沿重儿子下探
    }
}
inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}

int cnt;
void add(int x, int y) { to[++cnt] = y; nxt[cnt] = head[x]; head[x] = cnt; }

int main() {
    fast;
    int n = rd();
    for (int i = 1, x, y; i < n; ++i) { x = rd(), y = rd(); add(x, y); add(y, x); }
    qry(1,1); dx = res+1; dep[1] = 1; dfs(1,-1);
    solve();
    return 0;
}
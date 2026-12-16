//
// Created by Psy.C on 2026/12/16.
//

/**
真正学会的起点..
每个矩形被映射成 4 个"区间" (l, r)：

t	构造	含义	用途
0	(xl, xr)	x 区间原序	按 x 左端排序找竖切
1	(-xr, -xl)	x 区间取反	等价反向，用于逆序扫描
2	(yl, yr)	y 区间原序	按 y 下端排序找横切
3	(-yr, -yl)	y 区间取反	等价反向
tr(t, id) 生成第 t 维上的区间。用 4 个维度统一处理，把"找竖直切分线 / 水平切分线"统一成同一套扫描逻辑，减少代码重复
id[t][] 存按第 t 维排序后的矩形顺序。vec[块][t] 表示某子块内按维度 t 排序的矩形序列。初始全部矩形放进 块0（根块）
BFS 处理每个子块：若某块尚不能被切（找不到分界线）且块大小 >3，则无解输出 NO；否则继续分割
col[id] 记录某矩形当前属于哪个块。nxt 数组做跳过优化：跳过已经被切到其他块、或不符合条件的矩形（类似并查集路径压缩），避免 O(len²) 的重复扫描。
在 4 个维度上并行推进 it[] 指针，维护每维当前连续覆盖段的最大右端点 cur[]。当某一维 t 出现 cur[t] 没有覆盖到下一个矩形的左端（即 cur[t] <= 下一个的 l）时，说明在该维上有一段真空走廊，可以从这里划一条分割线，把走廊左侧矩形完整切给一个新子块。找到就切、递归分裂；4 维都找不到切法则当前块无解
每切出一个新块 cnt（用 inq 防止重复入队），把它加进 BFS 队列，继续判断能否再切。全部切到每块 ≤3 而无冲突 → 输出 "YES"。

*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 0; i <= (n); ++i)
using namespace std;

template<class T>
void read(T& x) {
    int f = 0, ch = 0; x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
}
template<typename T,typename... Args>
void read(T& t,Args&... args) {
    read(t); read(args...);
}

constexpr int N = 1e5+5, inf = 1e9;

struct node { int xl, xr, yl, yr; } p[N];
struct node2 {
    int l, r, id;
    bool friend operator<(node2 a, node2 b) {
        if (a.l == b.l && a.r == b.r) return a.id < b.id;
        return a.l == b.l ? a.r < b.r : a.l < b.l;
    }
} a[4][N];

int n, col[N], inq[N], id[4][N], nxt[4][N];
vector<int> vec[N][4];
void solve() {
    read(n);
    queue<int> q;
    auto tr = [&](int t, int id) {
        if (t == 0) return node2{p[id].xl,p[id].xr,id};
        if (t == 1) return node2{-p[id].xr,-p[id].xl,id};
        if (t == 2) return node2{p[id].yl,p[id].yr,id};
        if (t == 3) return node2{-p[id].yr,-p[id].yl,id};
        return node2();
    };
    rep(i,n) col[i] = inq[i] = 0;
    rep(i,n) rep(t,3) vec[i][t].clear();
    for (int i = 1; i <= n; i++) {
        read(p[i].xl,p[i].yl,p[i].xr,p[i].yr);
        rep(t,3) a[t][i] = tr(t,i);
        rep(t,3) id[t][i] = i;
    }
    rep(t,3) {//只处理 t=0,1,2（维度3虽定义但数组到3）
        id[t][n+1] = n+1;
        sort(id[t]+1,id[t]+n+1,[&](int x, int y) {
            return a[t][x] < a[t][y];
        });
        for (int i = 1; i <= n; i++) vec[0][t].push_back(id[t][i]);//初始都放在"块0"的t维度列表里
    }
    q.push(0);//根块入队
    int cnt = 0;
    while (!q.empty()) {
        int x = q.front(); q.pop();
        int len = (int)vec[x][0].size();
        if (vec[x][0].size() <= 3) continue;
        int now = 0;
        rep(t,3) rep(i,len) nxt[t][i] = i+1;//next 指针初始指向下一个
        auto ne = [&](int t, int i) {
            int j;
            for (j = nxt[t][i]; j != len+1; j = nxt[t][j])
                if (col[vec[x][t][j-1]] == x) break;//还属于本块
            nxt[t][i] = j;//记忆化跳过
            return j;
        };
        while (now+3 < len) {
            int flg = 0, it[4] = {0,0,0,0}, cur[4] = {-inf,-inf,-inf,-inf};
            while (1) {
                rep(t,3) it[t] = ne(t,it[t]);
                if (ne(0,it[0]) == len+1) break;//扫描完
                rep(t,3) cur[t] = max(cur[t],a[t][vec[x][t][it[t]-1]].r);//累计当前扫描段的最大右端
                rep(t,3) if (cur[t] <= a[t][vec[x][t][ne(t,it[t])-1]].l) {
                    int np = 0, ed = ne(t,it[t]); ++cnt;
                    while (1) {
                        np = ne(t,np);
                        if (np == ed) break;
                        col[vec[x][t][np-1]] = cnt; ++now;
                    }
                    flg = 1; break;
                }
                if (flg) break;
            }
            if (!flg) { cout << "NO\n"; return; }
        }
        rep(t,3) rep(i,len-1) {
            int k = vec[x][t][i];
            if (col[k] != x) {//已不属于本块（被切走了）
                vec[col[k]][t].push_back(k);//加入它现在所属的新块
                if (!inq[col[k]]) inq[col[k]] = 1, q.push(col[k]);//新块入队
            }
        }
    }
    cout << "YES\n";
}


int main() {
    fast;
    solve();
    return 0;
}
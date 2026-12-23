//
// Created by Psy.C on 2026/12/23.
//

/**
真正学会的起点..
输入 n 个格点（坐标 (x,y)，4/8 连通）。
要求找出一个删点顺序，使得当逐个删除点时，剩下的每个点都与"白色空间"保持某种连通行，最终全部删完且合法（输出 YES + 顺序），否则 NO。
关键点是 check()：判断某个点能否被安全删除（它被删后不破坏剩下图中点的"白色可达性"）。删点过程用"白色洪水填充 + 二值标号"来模拟剩余可达区域。
整体是一个区间贪心删点：每次从 ans（safe 候选集合）中取字典序最大（rbegin）‍的点删除，删完后更新被影响的邻近点，直到删光
N：最大点数上限。D[8][2]：八个方向（4 主方向 + 4 对角）。V=2e9：用于哈希键拼接
n：点数；TGFD：题目输入给的一个额外参数（代码里其实没用到，只是读入）。
a[i]：第 i 个点坐标
把坐标 pair 哈希到编号。id[{x,y}] = 点号。
E[i]：点 i 的连接图（8 连通建边，见 main）。
dfn/low/num：Tarjan 时间戳、回溯值、时间计数。
st/tot：手写栈与栈顶（用来记录当前连通块）。
node：当前总节点数（初始 = n，Tarjan 每生成一个双连通分量会 ++node 创建虚点）。
cnt[i]：点 i 在多少个双连通分量中被包含（统计出现次数）。
cut[i]：标记 i 是否为"割点/危险点"（cnt ≠ 1 则为 1）。
s2[i]：辅助标记（该点是否被某个白色连通块触碰过，见 dfs）
white：每个"空格"（非钉子格）坐标的一个连通分量标号。值为 0 或 >=1 的连通块编号。
whiteqwq：在单次 dfs 中记录已访问过的空格（临时去重用）。
ans：当前所有"可安全删除"的点编号集合（set，自动排序，后面取 rbegin 即最大编号）。
todo：单次 dfs 里收集的所有经过的白空格，用于批量更新
dfn[x]=low[x]=++num; st[++tot]=x;：给 x 打时间戳，入栈。
addedge：一个 lambda——让 cnt[x] 和 cnt[y] 都 +1。注意这里 cnt 统计的是"某点被加入多少个双连通分量"。后面会新建一个虚点 ++node，把它和 x/y 各连一次，所以该点 cnt+1。
遍历 x 的邻居 y：
若 y 未访问：递归 tarjan(y)，然后 low[x]=min(low[x],low[y])。若 dfn[x] <= low[y]，说明 y 子树不能越过 x 到达 x 之上 → x 是割点，y 子树与 x 构成一个双连通分量。于是 addedge(x, ++node)（x 与新建虚点 node 连一次，cnt_x++、cnt_node++），然后弹栈：do { z = st[tot--]; addedge(z, node); } while(z != y); —— 把 y 到当前栈顶的所有点都与 node 相连，各 cnt+1。
若 y 已访问：low[x]=min(low[x],dfn[y])（经典回溯更新）。
结果：每个原图点 i 的 cnt[i] = 它所属双连通分量的个数。若 cnt[i] != 1（即出现在 ≥2 个分量里）说明它是能"断开"的点，即割点/关键点（在 main 中被标为 cut=1）
从起点 now 做 4 连通 BFS/DFS 填充，把当前连通的白空格都标上 white=1，同时把紧邻（4 向）的点的处理结果收集起来。
逐句：
if (whiteqwq.contains(now)) return;：已在本次访问中则返回（去重）。
whiteqwq.emplace(now); todo.emplace_back(now); white[now]=1;：把 now 加入已访问集、待办表、并标记 white=1。
前 4 个方向遍历 周围 4 邻：
若 (x,y) 是钉子点（id.contains），val=id[...]，s2[val]=1（记录该点被触碰过），若 !cut[val]（非割点）则把它插入 ans（候选删除集）。
后 4 个方向遍历 4 邻居：若邻居是白空格（white.contains），则递归 dfs(to)，把同一连通块填满。
注意区分：这里第一个循环用 4 向找"相邻钉子点"，第二个用 4 向（D[0..3]）继续扩散填充。两者方向集相同，但作用不同
把 (x,y) 所在连通块（此前为 white=0）整体重新标成 val。
递归向 4 邻居扩，只要邻居 white 存在且为 0（未标号）就继续用同一 val。
用途：main 里把所有 white==0 的空格分成一个个独立的连通块，各给不同编号（1,2,...）。编号不同的白空格属于不同连通区域
遍历全部 8 方向，统计点 i 周围有多少个仍在图上的钉子点，返回该度数。
用于判断点 i 是否"还有较多相邻钉子"（后面 check 里 ck(p)>=2）
把点 x 的 cut 状态设为 k。
k==1（变成割点/危险）→ 从 ans 移除 x（不可再被安全删除）。
k==0 且 s2[x]（被触碰过且是安全点）→ 重新插入 ans。即状态切换
两个坐标都在 white 中且标号相等，才返回 1。用于检查"两点是否通过同一个白色连通块相连"。
判定两部分，只要任一部分成立就返回 true（安全）：
第一部分：若点 p 周围钉子 ≥2（ck(p)>=2），检查 8 方向每个相邻钉子 j，若"点 p 上下/左右 的某白格"和"点 p 另一轴的白格"在同一连通块（whiteequal），则安全。含义：p 被删后，它的两个邻居通过中间白空格仍能连通（不因删 p 断开）。
第二部分：遍历 4 主方向（D[0..1]）的两个方向：
检查 p 沿某方向相隔 1 的两个白格 (p+D[i]) 与 (p-D[i]) 是否同连通块（whiteequal）。
若同块，再检查沿该方向"两倍距离"的白格的横向/纵向栅栏是否完整（下面细看）。
一个具体方向分支：
当主方向是竖直（D[i][0]==0）时，检查 p 左右两侧（dx=-1,1）‍每侧在纵向 -1,0,+1 三格中是否至少有一个钉子。两侧都有钉子 → is=1 → 返回真。
水平方向分支对称（D[i][0]!=0 时检查上下两侧）。
语义：p 若沿竖直方向有"左右两侧的钉子栅栏"把空间隔开，则删除 p 不会把左右白空间连起来造成异常（保证连通块结构稳定）。
两大部分都返回 false → 不能安全删除

快速 IO；读 n、TGFD；读入每个点的坐标并建立 id 映射。
只有一个点时直接输出 YES 和点 1。
8 连通建图：对每个点，向 8 方向看，若邻居是钉子点则建双向边到 E。
node=n 初始化总点数。从 1 跑 Tarjan 找割点。若有点未被访问（!dfn[i]）说明图不连通 → 直接输出 NO。
凡是被计入 ≥2 个双连通分量（连通块）的点 → 标记 cut=1（危险/割点，不能被轻易删）。
把所有不是钉子点的相邻空格设为 white=0（待标号），同时找出坐标最大的空格 xxx 作为起始点。
从最大坐标空格开始做白色填充（见第四节）。这一步会把连通的白空格标 1，并让与它们相邻的安全钉子进入 ans。
对仍未标号（=0）的白空格，用 dfs2 依次标记为不同连通块编号（2,3,4...），从而区分出多个互不相通的白色区域。
for 内部 DEBUG 是调试代码（跳过）。
循环执行 n 次删点：ans.rbegin() 是 ans 中编号最大的元素，取出压入 Ans，并从 ans 中移除。取最大编号通常是贪心策略（先删大编号点）。
assert(ans.size())：确保还有可删点，否则程序崩溃（说明前面判断出错）
实际删除点 u：从 id 移除（不再是钉子），并把它的位置设为白空格=1（它变成了白色区域）。
然后从这个新白空格开始 dfs 扩散染色（todo.clear() 清空上次的待办表）。
对本次 dfs 接触到的所有白空格，检查其 8 方向的钉子点，并用 upd(点号, check(点号)) 重新评估每个邻近钉子点的安全性：
check 判断该钉子在删除 u 后是否仍安全。
upd 根据结果把它加入或移出 ans。
（#ifdef DEBUG / #ifdef BEF 部分为调试/废弃代码，跳过高亮说明，但它内部引用了未定义 mp，说明确实是被宏关闭的死代码。）
循环结束时所有点都被删完。reverse(Ans) 把删除顺序倒过来输出 —— 因为正着是"删除顺序"，倒序就是合理的"插入/构建顺序"（题目可能要求的是另一个方向）。
输出 YES 和顺序。
*/
#include <bits/stdc++.h>
using namespace std;
const int N = 1.5e5 + 5;
const int D[8][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}, {-1, -1}, {1, 1}, {1, -1}, {-1, 1}};
const int V = 2e9;

int n, TGFD;
struct Point { int x, y; } a[N];

struct pair_hash {
    long long operator()(const pair<int, int> &p) const {
        return 1ll * p.first * V + p.second;
    }
};
unordered_map<pair<int, int>, int, pair_hash> id;
vector<int> E[N];

int dfn[N], low[N], num, node, st[N], tot, cnt[N * 2], cut[N];
bool s2[N];
inline void tarjan(int x) {
    dfn[x] = low[x] = ++num; st[++tot] = x;
    function addedge = [] (int x, int y) { ++cnt[x]; ++cnt[y]; };
    for (int y : E[x])
        if (!dfn[y]) {
            tarjan(y); low[x] = min(low[x], low[y]);
            if (dfn[x] <= low[y]) {
                int z; addedge(x, ++node);
                do addedge(z = st[tot--], node); while (z != y);
            }
        } else low[x] = min(low[x], dfn[y]);
}

unordered_set<pair<int, int>, pair_hash> whiteqwq;
unordered_map<pair<int, int>, int, pair_hash> white;
set<int> ans;
vector<pair<int, int>> todo;

inline void dfs(pair<int, int> now) {
    if (whiteqwq.contains(now)) return;
    whiteqwq.emplace(now); todo.emplace_back(now); white[now] = 1;
    for (int k = 0; k < 4; ++k) {
        int x = now.first + D[k][0], y = now.second + D[k][1];
        if (id.contains({x, y})) {
            int val = id[{x, y}];
            s2[val] = 1;
            if (!cut[val]) ans.insert(val);
        }
    }
    for (int i = 0; i < 4; ++i) {
        pair<int, int> to = make_pair(now.first + D[i][0], now.second + D[i][1]);
        if (white.contains(to)) dfs(to);
    }
}
void dfs2(int x, int y, int val) {
    white[{x, y}] = val;
    for (int k = 0; k < 4; ++k) {
        int _x = x + D[k][0], _y = y + D[k][1];
        if (white.contains({_x, _y}) && white[{_x, _y}] == 0) dfs2(_x, _y, val);
    }
}

inline int ck(int i) {
    auto [x, y] = a[i];
    int ans = 0;
    for (auto i : D) {
        int xx = x + i[0], yy = y + i[1];
        if (id.contains({xx, yy})) ++ans;
    }
    return ans;
}
inline void upd(int x, int k) {
    cut[x] = k;
    if (k == 1) ans.erase(x);
    else if (s2[x]) ans.insert(x);
}

#ifdef BEF
void work(int x, int y) {
    for (int i = 4; i < 8; ++i) {
        int _x = x + D[i][0], _y = y + D[i][1];
        if (white.find({_x, _y}) == white.end() || white[{_x, _y}] != white[{x, y}]) continue;
        int i1 = id.find({x + D[i][0], y}) == id.end() ? 0 : id[{x + D[i][0], y}],
            i2 = id.find({x, y + D[i][1]}) == id.end() ? 0 : id[{x, y + D[i][1]}];
        if (!i1 || !i2) {
            if (i1) mp[i1] |= 0;
            if (i2) mp[i2] |= 0;
        } else {
            if (i1) mp[i1] |= (ck(i1) >= 2);
            if (i2) mp[i2] |= (ck(i2) >= 2);
        }
    }
    for (int i = 0; i < 4; ++i) {
        int _x = x + D[i][0] * 2, _y = y + D[i][1] * 2;
        if (white.find({_x, _y}) == white.end() || white[{_x, _y}] != white[{x, y}]) continue;
        _x = x + D[i][0], _y = y + D[i][1];
        if (id.find({_x, _y}) != id.end()) {
            if (D[i][0] == 0) {
                bool is = 1;
                for (int dx : {-1, 1}) {
                    bool flg = 0;
                    for (int dy : {-1, 0, 1})
                        if (id.find({_x + dx, _y + dy}) != id.end()) { flg = 1; break; }
                    if (!flg) { is = 0; break; }
                }
                mp[id[{_x, _y}]] |= is;
            } else {
                bool is = 1;
                for (int dy : {-1, 1}) {
                    bool flg = 0;
                    for (int dx : {-1, 0, 1})
                        if (id.find({_x + dx, _y + dy}) != id.end()) { flg = 1; break; }
                    if (!flg) { is = 0; break; }
                }
                mp[id[{_x, _y}]] |= is;
            }
        }
    }
}
#endif

bool whiteequal(int x, int y, int _x, int _y) {
    if (!white.contains({x, y})) return 0;
    if (!white.contains({_x, _y})) return 0;
    return white[{x, y}] == white[{_x, _y}];
}
bool check(int p) {
    if (ck(p) >= 2) {
        for (auto i : D) {
            int x = a[p].x + i[0], y = a[p].y + i[1];
            if (id.contains({x, y})) {
                int j = id[{x, y}];
                if (whiteequal(a[p].x + i[0], a[p].y, a[p].x, a[p].y + i[1])) return 1;
            }
        }
    }
    for (int i = 0; i < 2; ++i) {
        if (!whiteequal(a[p].x + D[i][0], a[p].y + D[i][1], a[p].x - D[i][0], a[p].y - D[i][1])) continue;
        if (D[i][0] == 0) {
            bool is = 1;
            for (int dx : {-1, 1}) {
                bool flg = 0;
                for (int dy : {-1, 0, 1})
                    if (id.contains({a[p].x + dx, a[p].y + dy})) { flg = 1; break; }
                if (!flg) { is = 0; break; }
            }
            if (is) return 1;
        } else {
            bool is = 1;
            for (int dy : {-1, 1}) {
                bool flg = 0;
                for (int dx : {-1, 0, 1})
                    if (id.contains({a[p].x + dx, a[p].y + dy})) { flg = 1; break; }
                if (!flg) { is = 0; break; }
            }
            if (is) return 1;
        }
    }
    return 0;
}

int main() {
    ios::sync_with_stdio(0);
    cin >> n >> TGFD;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i].x >> a[i].y;
        id[{a[i].x, a[i].y}] = i;
    }
    if (n == 1) return cout << "YES\n1\n", 0;
    for (int i = 1; i <= n; ++i)
        for (auto k : D) {
            int x = a[i].x + k[0], y = a[i].y + k[1];
            if (id.contains({x, y})) {
                int j = id[{x, y}];
                E[i].emplace_back(j); E[j].emplace_back(i);
            }
        }
    node = n; tarjan(1);
    for (int i = 1; i <= n; ++i) if (!dfn[i]) return cout << "NO\n", 0;

    for (int i = 1; i <= n; ++i) if (cnt[i] != 1) cut[i] = 1;

    pair<int, int> xxx = {-2e9, -2e9};
    for (int i = 1; i <= n; ++i)
        for (auto k : D) {
            int x = a[i].x + k[0], y = a[i].y + k[1];
            if (!id.contains({x, y})) white[{x, y}] = 0, xxx = max(xxx, make_pair(x, y));
        }
    dfs(xxx);
    int tot = 1;
    for (int i = 1; i <= n; ++i)
        for (auto k : D) {
            int x = a[i].x + k[0], y = a[i].y + k[1];
            if (white.contains({x, y}) && white[{x, y}] == 0) dfs2(x, y, ++tot);
        }
    vector<int> Ans;
    for (int op = 1; op <= n; ++op) {
        assert(ans.size());
        int u = *ans.rbegin(); Ans.push_back(u); ans.erase(prev(ans.end()));

#ifdef DEBUG
        cerr << "del " << u << "\n";
        if (u == 1622) exit(-1);
#endif
        id.erase(make_pair(a[u].x, a[u].y)); white[{a[u].x, a[u].y}] = 1;
        todo.clear(); dfs(make_pair(a[u].x, a[u].y));
        for (auto [x, y] : todo) {
            for (auto i : D) {
                int _x = x + i[0], _y = y + i[1];
                if (id.contains({_x, _y}))
                    upd(id[{_x, _y}], check(id[{_x, _y}]));
            }
        }

#ifdef DEBUG
        cerr << "1622 is " << cut[1622] << "\n";
        for (int dy = -3; dy <= 3; ++dy, cerr << "\n")
            for (int dx = -3; dx <= 3; ++dx) {
                int x = a[1622].x + dx, y = dy + a[1622].y;
                if (id.find({x, y}) != id.end()) cerr << id[{x, y}] << " ";
                else if (white.find({x, y}) != white.end()) cerr << "W" << white[{x, y}] << " ";
                else cerr << "-1 ";
            }
#endif
#ifdef BEF
        mp.clear();
#endif
    }
#ifdef DEBUG
    return 0;
#endif
    ranges::reverse(Ans);
    cout << "YES\n";
    for (int i : Ans) cout << i << "\n";
    return 0;
}


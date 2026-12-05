//
// Created by Psy.C on 2026/12/5.
//

/**
真正学会的起点..
q：待查询的 (u,v) 对列表。
res：查询结果（0/1 数组）。
ask() 把 q 里所有 (u,v) 一次性发给裁判：格式 Q <数量> <u1> <v1> <u2> <v2> ...。
读回一行 str，每个字符 '0'/'1' 表示对应那一对是否为同类（1=同类，0=不同）。
存进 res，清空 q。
if (q.empty()) return;：没有要问的就直接返回
普通并按秩合并：merge 把两个集合合并，find 找根（未做路径压缩，用递归）
T 组测试，每组 n 个元素。
目标是把 n 个元素分成 3 类（col 取值 0/1/2），互不相同类即不同组
第一步：一次性问所有奇数位置对 (1,2),(3,4),(5,6)...，答案若是 1（同类）则合并。
第二步：问所有偶数位置对 (2,3),(4,5),(6,7)...，同类则合并。
这样把相邻且同类的元素通过并查集结成"块"。最后 d 中每个集合代表一个"已经确定同类的组块"
找出所有块的"代表元素"（根），存入 pos[1..cnt]，共 cnt 个块，且这些块按下标升序排列。
每个数是某类，不同块可能同类也可能不同，需要进一步确定
每次问"隔一个块"的 (pos[i], pos[i+2]) 是否同类，结果存进 pre[i+2]。
分三种偏移把 (i, i+2) 的三组（i=1,2,3 起步）分别批量询问。
这样得到了每相邻的三个块中，第一个和第三个是不是同类的信息 pre[i+2]。
这一步是为了在"每相邻3块"的小窗口内确定相对关系
先固定前两个块的颜色 pos[1]=0、pos[2]=1。
从第 3 块开始递推：
若 pre[i] == 0（即 pos[i] 与 pos[i-2] 不同类）→ 由于只有 3 种颜色，且 col[pos[i-1]]、col[pos[i-2]] 已确定，pos[i] 取剩下的第三种：col = 3 - col[i-1] - col[i-2]。
若 pre[i] == 1（同类）→ col[pos[i]] = col[pos[i-2]]（与前前个同色）。
本质是利用三色约束 + 相邻三元信息递推出每个块的颜色
对每个元素 i，其所属块的根是 d.find(i)，其颜色 col[根] 决定它进 ans[0]/ans[1]/ans[2]。
输出：先 A <三组大小>，再分别输出三组元素下标
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ii pair<int, int>
using namespace std;

constexpr int N = 1e5+10;

vector<ii> q;
vector<bool> res;
char str[N];
void ask() {
    if (q.empty()) return;
    res.clear();
    cout << "Q " << (int)q.size();
    for (auto [fst, snd] : q) cout << " " << fst << ' ' << snd;
    cout << endl;
    cin >> str;
    for (int i = 0; i < q.size(); i++) res.push_back(str[i]-'0');
    q.clear();
}
struct DSU {
    int fa[N], sz[N];
    void init(int n) { for (int i = 1; i <= n; i++) fa[i] = i, sz[i] = 1; }
    int find(int x) { return x == fa[x] ? x : find(fa[x]); }
    void merge(int x, int y) {
        x = find(x), y = find(y);
        if (x == y) return;
        if (sz[x] > sz[y]) swap(x, y);
        fa[x] = y, sz[y] += sz[x];
    }
} d;

int T, n, cnt, pos[N], pre[N], col[N];
vector<int> ans[3];
int main() {
    fast;
    cin >> T;
    while (T--) {
        cin >> n; d.init(n); cnt = 0;
        ans[0].clear(); ans[1].clear(); ans[2].clear();
        for (int i = 1; i < n; i += 2) q.emplace_back(i,i+1);
        ask();
        for (int i = 1, j = 0; i < n; i += 2, j++)
            if (res[j]) d.merge(i,i+1);
        for (int i = 2; i < n; i += 2) q.emplace_back(i,i+1);
        ask();
        for (int i = 2, j = 0; i < n; i += 2, j++)
            if (res[j]) d.merge(i,i+1);
        for (int i = 1; i <= n; i++)
            if (i == d.find(i)) pos[++cnt] = i;
        for (int i = 1; i+2 <= cnt; i += 3) q.emplace_back(pos[i],pos[i+2]);
        ask();
        for (int i = 1, j = 0; i+2 <= cnt; i += 3, j++) pre[i+2] = res[j];
        for (int i = 2; i+2 <= cnt; i += 3) q.emplace_back(pos[i],pos[i+2]);
        ask();
        for (int i = 2, j = 0; i+2 <= cnt; i += 3, j++) pre[i+2] = res[j];
        for (int i = 3; i+2 <= cnt; i += 3) q.emplace_back(pos[i],pos[i+2]);
        ask();
        for (int i = 3, j = 0; i+2 <= cnt; i += 3, j++) pre[i+2] = res[j];
        col[pos[1]] = 0, col[pos[2]] = 1;
        for (int i = 3; i <= cnt; i++) {
            if (pre[i] == 0) col[pos[i]] = 3 - col[pos[i-1]] - col[pos[i-2]];
            else col[pos[i]] = col[pos[i-2]];
        }
        for (int i = 1; i <= n; i++) ans[col[d.find(i)]].push_back(i);
        cout << "A " << (int)ans[0].size() << ' ' << (int)ans[1].size() << ' ' << (int)ans[2].size() << endl;
        for (int v : ans[0]) cout << v << ' '; cout << endl;
        for (int v : ans[1]) cout << v << ' '; cout << endl;
        for (int v : ans[2]) cout << v << ' '; cout << endl;
    }
    return 0;
}
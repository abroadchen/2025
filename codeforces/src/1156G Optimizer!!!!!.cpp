//
// Created by Psy.C on 2026/12/10.
//

/**
真正学会的起点..
N = 2e5+5	数组长度上限
M = 13252491	哈希/标记数组大小（足够大的质数级空间）
63	自定义字符编码基数（每字符一"位"，多字符编码成一个整数）
vis[M]	标记某编码值是否"已被占用/需要在输出中出现"
s (set)	记录已输出的节点
d[N]	记录每个"新造内部节点"的操作类型与左右操作数
ans	收集最终要输出的式子集合
63 进制编码：代码把字符串（由小写字母 a–z、大写 A–Z、数字 0–9 共 62 种字符 + 序号）映射成整数。ctoi 把字符转成 1–62 的"位值"，itos 反向还原成字符串。多字符拼成一个整数时按 63 进制展开（x*63 + ctoi(c)）。
映射表：小写字母 1–26，大写 27–52，数字 53–62。共 62 个有效值（另有值 0 留作"无/哨兵"，63 进制满 0–62）
把一个 63 进制整数转回字符串：反复取 x%63（最低"位"），itoc 还原成字符，插到 res 开头（因为取的是低位，需倒序才能得到正确串序），然后 x/=63 去掉该位。
⚠️ 注意：x 为 0 时返回空串。调用方需保证 x 非 0。

入口条件检查：若节点 p 是被标记的"原值节点"（vis[p]），或已经输出过（在 s 中），则直接返回，不再展开
递归处理 p 的左操作数和右操作数（先输出子表达式）。g=0 表示子节点没有根的"整体代换目标"，直接以其自身编码拆解。
决定等式左侧：若有 g（整体替换目标），左侧写 g 对应字符串；否则写 p 自身。
拼上 = 和左操作数。
根据操作类型 d[p].first 输出对应运算符：1→#，2→$，3→^，4→&。
拼上右操作数，把完整式子存入 ans，并把 p 标记为已输出（s.insert(p)）。
dfs 本质：深度优先遍历一棵"表达式树"，输出每个内部节点的等价式（左右操作数先展开），叶子是原值节点或已输出节点则停止

判断一个编码值 x 是否"非法/需要避开"。
while (x>=63): 检查 63 进制表示中是否有值为 0 的位（x%63==0），有则返回 true（应避开）。
x/=63 迭代到最高位。
退出循环后（x < 63，即只剩最高一位）：return x >= 53，即最高位如果是数字 0–9（编码 53–62）则视为"需要避开"。
⚠️ 这里混合判断的是：编码为 0 的位（会导致 itos 出错/歧义）或最高位是数字的情况，这些编码不能用作"新造节点名"。这保证新生成的命名不会与合法值冲突

读入操作数 n。
g = 把三个字符 'r','e','s' 按 63 进制拼成的编码，即字符串 "res" 的编码值（目标变量名）
res[i]: 第 i 条语句的目标（等号左侧变量名编码）。
op[i]: 操作类型（0=赋值，1–4=四类运算）。
l[i], r[i]: 左右操作数编码。
now[M]: 每个编码当前"实际值/实际指向"（替代地图，做变量跟踪）。
mp: 从"操作+左右操作数"三元组 → 新造节点编号的映射（去重）
读入第 i 个字符串式子 c（如 abc=def#ghi），len 为长度。
记录 '=' 位置 p，以及四类运算符位置 q。
提取等号左侧字符串（c[1..p-1]）转成编码存入 res[i]。
若无运算符（q=0），则这是纯赋值语句：op[i]=0，右侧全部是左操作数，编码存入 l[i]。
若有运算符：记录 op 类型（###→1,$→2,^→3,&→4），运算符左边字符串 → l[i]，右边 → r[i]。
把所有出现的变量名（左、右操作数、结果目标）都标记为 vis=1（这些是"真实存在的价值节"，新编号器需避开它们）
初始化 now：每个变量当前"指向自己"（尚未替换）
若目标 "res" 从未出现在任何式子中，则无解，直接输出 0 并结束。
x 从 1 开始，不断跳过那些 ok(x)==true（编码非法：含 0 位或最高位是数字）或 vis[x]==true（已存在的值）的编码，找到第一个合法且未被占用的编号。这保证新造节点名不与现有变量冲突。
若是纯赋值：now[res[i]] 直接指向 now[l[i]]（变量替换：目标"跟随"右值当前的指向）。
若是运算：构造三元组 t = (op, 左当前值, 右当前值)。
若该三元组已出现过（在 mp 中）→ 直接复用已有编号 now[res[i]] = mp[t]（实现去重：相同的"操作+相同操作数"只新建一次）。
否则 → 把三元组存入 d[x]，登记 mp[t]=x，now[res[i]]=x，x++（分配新编号）
若目标 "res" 的实际指向 now[g] 是已存在的真实值节点（vis）且不等于自身（即被替换了），则输出一行 res=<now值>，表示"res 实际上等价于另外那个已存在变量"。
从 now[g]（目标实际指向的节点）出发，g 作为整体替换目标，递归展开表达式树，把每一步等价式加入 ans。这生成一组式子，使得从现有赋值逐步推出 res 的定义（证明其与某已有值等价）——即题目要求的"用已定义的量重写 res"。
先输出式子总数（ans.size），再逐行输出每个式子。
⚠️ 顺序上：ans 里先是"res="的简单替换（若有），然后是 dfs 展开的递归式。输出顺序要与生成顺序一致。
*/
#include <bits/stdc++.h>
#define rep(i,n) for (int i=1; i<=n; i++)
#define ii pair<int,int>
using namespace std;

constexpr int N = 2e5+5, M = 13252491;
template<class T>
void read(T& x) {
    int f = 0, ch = 0; x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
}
template<class T>
void write(T x) {
    if (x < 0) { putchar('-'); x = -x; }
    T y = 1;
    int len = 1;
    for (; y <= x/10; y *= 10) ++len;
    for (; len; --len, x %= y, y /= 10) putchar(x/y+48);
}
int ctoi(char c) {
    if (c >= 'a' && c <= 'z') return c-'a'+1;
    if (c >= 'A' && c <= 'Z') return c-'A'+27;
    if (c >= '0' && c <= '9') return c-'0'+53;
    assert(false);
}
int itoc(int x) {
    if (x >= 1 && x <= 26) return x-1+'a';
    if (x >= 27 && x <= 52) return x-27+'A';
    if (x >= 53 && x <= 62) return x-53+'0';
    assert(false);
}

string itos(int x) {
    string res;
    while (x != 0) {
        res.insert(res.begin(),itoc(x%63));
        x/=63;
    }
    return res;
}

set<int> s;
bool vis[M];
pair<int,ii> d[N];
vector<string> ans;
void dfs(int p, int g) {
    if (vis[p] || s.contains(p)) return;
    dfs(d[p].second.first,0); dfs(d[p].second.second,0);
    string res;
    if (g != 0) res += itos(g); else res += itos(p);
    res.push_back('='); res += itos(d[p].second.first);
    if (d[p].first == 1) res.push_back('#');
    if (d[p].first == 2) res.push_back('$');
    if (d[p].first == 3) res.push_back('^');
    if (d[p].first == 4) res.push_back('&');
    res += itos(d[p].second.second);
    ans.push_back(res); s.insert(p);
}
bool ok(int x) {
    while (x >= 63) {
        if (x%63 == 0) return 1;
        x/=63;
    }
    return x >= 53;
}

int n, res[N], op[N], l[N], r[N], now[M];
map<pair<int,ii>,int> mp;
int main() {
    read(n);
    int g = ctoi('r')*63*63+ctoi('e')*63+ctoi('s');
    rep(i,n) {
        char c[25]; scanf("\n%s", c+1);
        int len = strlen(c+1), p = 0, q = 0;
        rep(j,len) {
            if (c[j] == '=') p = j;
            if (c[j] == '#' || c[j] == '$' || c[j] == '^' || c[j] == '&') q = j;
        }
        rep(j,p-1) res[i] = res[i]*63+ctoi(c[j]);
        if (q == 0) {
            op[i] = 0;
            for (int j = p+1; j <= len; j++) l[i] = l[i]*63+ctoi(c[j]);
        } else {
            if (c[q] == '#') op[i] = 1;
            if (c[q] == '$') op[i] = 2;
            if (c[q] == '^') op[i] = 3;
            if (c[q] == '&') op[i] = 4;
            for (int j = p+1; j <= q-1; j++) l[i] = l[i]*63+ctoi(c[j]);
            for (int j = q+1; j <= len; j++) r[i] = r[i]*63+ctoi(c[j]);
        }
        vis[l[i]] = vis[r[i]] = vis[res[i]] = 1;
        now[l[i]] = l[i], now[r[i]] = r[i]; now[res[i]] = res[i];
    }
    if (!vis[g]) { cout << "0\n"; return 0; }
    int x = 1;
    rep(i,n) {
        while (ok(x) || vis[x]) x++;
        if (op[i] == 0) now[res[i]] = now[l[i]];
        else {
            pair<int,ii> t = {op[i],{now[l[i]],now[r[i]]}};
            if (mp.contains(t)) now[res[i]] = mp[t];
            else { d[x] = t, mp[t] = x; now[res[i]] = x++; }
        }
    }
    if (vis[now[g]] && now[g] != g) {
        string ret;
        ret += itos(g); ret.push_back('='); ret += itos(now[g]);
        ans.push_back(ret);
    }
    dfs(now[g],g);
    write(ans.size()), putchar('\n');
    for (auto i : ans) cout << i << '\n';
    return 0;
}
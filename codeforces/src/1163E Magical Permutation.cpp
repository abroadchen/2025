//
// Created by Psy.C on 2026/12/11.
//

/**
真正学会的起点..
标准线性基插入：从高位到低位，若当前位无人占用则放入 b[i] 并记录到 a[k]，否则异或掉继续；
a[] 存放插成功的原值向量，k 是基向量个数。
从 0 出发，每次异或一个基向量 a[i] 到达未访问的新值并递归；
由于基向量线性无关，异或不同组合能遍历整个张成空间（2^k 个不同值）；
当 x == 1<<m（已访问 2^m 个）时退出。这是用 DFS 生成一种"每次走到未访问邻点"的顺序。
外层 i 从 0 到 20，不断把比 2^i 小的数全部插入；
若此刻基向量个数 k == i，说明这些基向量的高位都落在 < 2^i 内，能恰好张成 m=i 位的全空间 → m=i；
因条件随 i 增大而持续满足，最终 m 取满足条件的最大 i；
之后清空基，只用 < 2^m 的数重新建基（这些足以张成 m 位空间），再 DFS 输出遍历序列。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for(int i=1;i<=n;i++)
#define per(i,n) for(int i=n;i>=0;i--)
using namespace std;

constexpr int N = 2e5+10;

int b[20], a[20], k;
void insert(int x) {
    int t = x;
    per(i,20) if (x>>i&1) {
        if (!b[i]) { b[i] = x; a[++k] = t; break; }
        x ^= b[i];
    }
}

int m, vis[N*10];
void dfs(int x, int num) {
    cout << num << ' ';//输出当前值
    if (x == 1<<m) exit(0);//走满 2^m 个
    vis[num] = 1;
    rep(i,k) if (!vis[num^a[i]]) dfs(x+1,num^a[i]);
}
template<class T>
void read(T& x) {
    int f = 0, ch = 0; x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
}

int n, s[N];
int main() {
    fast;
    read(n);
    rep(i,n) read(s[i]);
    sort(s+1,s+n+1);//排序，便于按位数分批插入
    for (int i = 0, j = 1; i <= 20 && j <= n; i++) {
        while (s[j] < 1<<i && j <= n) insert(s[j++]);//插入所有 < 2^i 的数
        if (k == i) m = i;//能用 i 个基向量张成 i 位 ⇒ 更新 m
    }
    cout << m << '\n';
    k = 0; memset(b,0,sizeof b);//重置线性基
    rep(i,n) if (s[i] < 1<<m) insert(s[i]);//用 < 2^m 的数重建基
    dfs(1,0);//遍历输出
    return 0;
}
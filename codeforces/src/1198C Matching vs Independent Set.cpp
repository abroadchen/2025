//
// Created by Psy.C on 2026/12/26.
//

/**
真正学会的起点..
逐条读边，只要边的两个端点都还没被之前选中的边占过，就把这条边加入匹配候选区 a[]，并标记两个端点。
这相当于一边读一边构建一个"极大匹配"——典型的贪心匹配。
由于每选一条边就占用 2 个顶点，选出 k 条边共占用 2k 个顶点。
情况 A：tot >= n，输出匹配

说明贪心一共选出了至少 n 条两两不共端点的边，直接输出前 n 条即可 → Matching。
情况 B：tot < n（选出的边不足 n 条）

因为每条边占 2 个顶点，选了 tot 条边就只占用了 2·tot 个顶点。
当前 tot < n，所以 2·tot < 2n，则未被占用的顶点数 = 3n − 2·tot > 3n − 2n = n，即至少还有 > n 个顶点空闲。
而这些空闲顶点两两之间必然没有边（否则那条边在贪心时就会被选中）——所以它们构成独立集。
于是只需从空闲顶点里挑出 n 个输出 → IndSet。
从头扫顶点号，把还没被占用的（v[i]==0 的）依次输出 n 个。
*/
#include <bits/stdc++.h>
#define rep(i,n) for (int i = 1; i <= n; i++)
using namespace std;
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
constexpr int N = 5e5+10;
int n, m, a[N], tot;
bool v[N];
void solve() {
    read(n); read(m); tot = 0;
    rep(i,n*3) v[i] = 0;
    rep(i,m) {
        int x, y; read(x), read(y);
        if (!v[x] && !v[y]) a[++tot] = i, v[x] = v[y] = 1;
    }
    if (tot >= n) {
        cout << "Matching\n";
        rep(i,n) write(a[i]), putchar(' ');
    } else {
        cout << "IndSet\n";
        tot = 0;
        for (int i = 1; i <= n*3 && tot < n; i++)
            if (!v[i]) write(i), putchar(' '), tot++;
    }
    cout << '\n';
}

int T;
int main() {
    read(T);
    while (T--) solve();
    return 0;
}
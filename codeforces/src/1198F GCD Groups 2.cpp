//
// Created by Psy.C on 2026/12/26.
//

/**
真正学会的起点..
维护两个组的当前 gcd：g1（组1）、g2（组2）。
按随机顺序逐个处理元素：
若把它加进组1 能让 g1 的 gcd 变小/产生变化（gcd(g1, x) != g1，即 x 带来了新质因子），就放进组1；
否则（对组1 gcd 无贡献）放进组2。
若某次随机顺序下 g1==1 && g2==1，则说明找到一组可行划分，输出

a[] 是我们唯一的数据来源（数值），必须保持不变，后面还要反复用。
每一轮随机都要换一种处理顺序——于是把顺序存进 b[]，每次对 b[] 打乱，a[] 一动不动。
取出数据时用 a[b[i]]：b[i] 是"第几个原数"，a[b[i]] 就是"那个原数的值"。
记录答案也用 ans[b[i]]：把归属（组1/组2）写回到原始下标对应的 ans 位置。
*/
#include <bits/stdc++.h>
#define rep(i,n) for (int i = 1; i <= n; i++)
#define ll long long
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
constexpr int N = 1e5+5;

int gcd(int x, int y) {
    if (!y) return x;
    return gcd(y, x % y);
}
int n, a[N], b[N], ans[N];
int main() {
    read(n); srand(time(nullptr));
    rep(i,n) read(a[i]), b[i] = i;
    ll bt = clock();
    while (clock()-bt < CLOCKS_PER_SEC*0.45) {
        random_shuffle(b+1,b+1+n);
        int g1 = 0, g2 = 0;
        rep(i,n) {
            int now = gcd(g1,a[b[i]]);
            if (now^g1) { g1 = now; ans[b[i]] = 1; }
            else { g2 = gcd(g2,a[b[i]]); ans[b[i]] = 2; }
        }
        if (g1 == 1 && g2 == 1) {
            puts("YES");
            rep(i,n) write(ans[i]), putchar(' ');
            return 0;
        }
    }
    puts("NO");
    return 0;
}
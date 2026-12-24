//
// Created by Psy.C on 2026/12/24.
//

/**
真正学会的起点..
log10(x)+1 = x 的十进制位数。
⚠️ 浮点精度隐患：log10 是浮点，"10 的整幂 - 1"（如 999 → log10≈2.999...可能取整出错）。一般 get 应用循环数位，这里用 log10 有极小概率算错（如 1000 这种情况），属现实隐患
p[i] = 10^i mod mod，预存位权
len[j] = 位数恰好为 j 的数的个数。
设当前数 a[i] 是拼接中的"低位部分"（它是一个多位数）。前面可能拼另一个数，该数的位数是 j（1-9）。两种"拼接方向"导致 a[i] 的每一位被 10 的某次幂放大：

经典 CF 题目（如 Codeforces 拼接求和题）里，一个数 x 作为"被拼在后/或被拼在前"，其每一位贡献的进位位数 = (前面那个数的位数) + (当前位的位置)。
这里对固定 j 累加的 sum：b[k]*p[k-1+min(j,k)] 和 b[k]*p[k-1+min(j,k-1)] —— 是"当前数作为低位、前面有位数为 j 的数"时，当前第 k 位（从低往高第 k 位，b[1] 是个位）的两种可能放大系数（min(j,k) 处理高位/低位边界）。
关键：res += sum * len[j] ——因为前面"位数为 j 的候选数"有 len[j] 个，每个都会作为该 j 的实例，所以当前数的这一组位权贡献要重复 len[j] 次。这正是把"每个 j 的所有数"统一计数的对称优化——不用两两遍历 O(n²)，而是按位数分组 O(n·10·位数)。

[ 前面的数(位数=j) ]  [ a[i] 的各位 ]   ← a[i] 从个位 k=1 开始，往高位 k=2,3...
a[i] 的第 k 位在整个新数里是"低位往上的第几位" = k，但它头顶上还压着前面那 j 位的数，所以它实际被 10 放大到第 j + k 位的量级？——不完全是，因为这取决于 a[i] 的总位数和第 k 位的相对位置。
关键：min(j,k) 就是处理这个边界差别的。它表示"前面数的位数 j"与"当前位自己的位次 k"二者取较小。
当 a[i] 还足够长，第 k 位离高位尚远、前面的 j 位会完整压在它上面 → 放大到 j + (k-1) 位量级 → 指数 j + (k-1)。
当第 k 位已经很高、或者数很短，前面的 j 位并没有把这一位完全盖住，重叠部分由 min(j,k) 兜底
k-1 是"a[i] 自身第 k 位从个位起的相对位置"，min(j,k) 是"前面 j 位数叠加造成的额外升位"，二者相加就是该位被 10 放大的总位数指数
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
#define ll long long
using namespace std;

constexpr int N = 1e5+1e2, M = 35, mod = 998244353;
ll get(ll x) { return (ll)(log10(x)+1); }

ll p[M], a[N], len[15],res, b[M];
int main() {
    fast;
    p[0] = 1;
    rep(i,32) p[i] = p[i-1]*10%mod;
    int n; cin >> n;
    rep(i,n) { cin >> a[i]; len[get(a[i])]++; }
    rep(i,n) {
        int cnt = 0; ll t = a[i];
        while (t) { b[++cnt] = t%10; t /= 10; }
        rep(j,10) {
            ll sum = 0;
            rep(k,cnt) {
                sum = (sum+b[k]*p[k-1+min(j,k)]%mod)%mod;
                sum = (sum+b[k]*p[k-1+min(j,k-1)]%mod)%mod;
            }
            res = (res+sum*len[j])%mod;
        }
    }
    cout << res << '\n';
    return 0;
}
//
// Created by Psy.C on 2026/12/23.
//

/**
真正学会的起点..
mx	区间内最大的 d（最深点深度）
mn	区间内最小的 d（最浅点深度）
lm	区间内 d[u] - 2d[v]（某点减某点前方最浅点两倍）的最大值 —— 形如"从左边某点出发到右边某点的半链"
rm	区间内 d[u] - 2d[v]（右侧点减左侧最浅点两倍）的最大值
ans	区间内能取到的最大直径 d[u]+d[v]-2d[lca]
每条边双向 dfs，v 深度 = x 深度+1，d[v]=d[x]+w 累积到根的距离。
进/出都记录 euler，形成长度为 rk 的欧拉序。
l[x] / r[x] = 点 x 在欧拉序中的首次 / 末次下标，正好覆盖 x 的子树区间（子树里所有点在欧拉序上都夹在 [l,r] 内且连续）
ans：左右子树的最大值，或跨中线的链：lm(R)+mx(L)（右的 lm 配左的 mx）与 rm(L)+mx(R)。
lm = max(左 lm, 右 lm, mx(R) - 2*mn(L))：右最深的点 减去 左最浅点两倍 → 跨左右的最长"到 LCA 的半链"。
rm 对称。
mn/mx 纯区间极值
因为 d[点] 全部 +Δ：
mn/mx（纯 d）也 +Δ。
lm=d[u]-2d[v]：u 加 Δ，v 是祖先最浅点也加 Δ → 净变化 -Δ，故 lm -= tag，rm 同理。
标准带 lazy 的区间加，因为每个点 d 等量变化，五个值里只有 lm/rm 特殊处理。
每条边编号 DD+1（1-indexed），U 取较深端点。因为边 (U,V) 权值改动，只影响 U 及 U 子树里点到根的距离，所以只需对欧拉序区间 [l[U], r[U]] 做区间加 del = EE - w[old]。
lstans = ans(1) 即整棵树当前直径，并在后续查询中参与输入解密（强制在线）。
*/
#include<bits/stdc++.h>
using namespace std;
const int N = 1e5 + 10;
typedef long long LL;
int euler[N * 2], rk, l[N], r[N];
int n, q, u[N], v[N], dep[N];
LL w[N], d[N], maxw, DD, EE;
struct SegmentTree {
	int l, r;
	LL mn, mx, lm, rm, ans, tag;
#define l(x) t[x].l
#define r(x) t[x].r
#define mn(x) t[x].mn
#define mx(x) t[x].mx
#define lm(x) t[x].lm
#define rm(x) t[x].rm
#define ans(x) t[x].ans
#define tag(x) t[x].tag
} t[N*2*4];
struct edge { int v, last; LL w; } E[N*2];
int head[N], tot;
void add(int u, int v, LL w) {
	E[++ tot].v = v; E[tot].w = w; E[tot].last = head[u]; head[u] = tot;
}
void dfs(int x, int fa) {
	euler[++ rk] = x; dep[x] = dep[fa] + 1;
	for(int i = head[x]; i; i = E[i].last) {
		int v = E[i].v; LL w = E[i].w;
		if(v == fa) continue;
		d[v] = d[x] + w; dfs(v, x); euler[++ rk] = x;
	}
}
void update(int p) {
	ans(p) = max(max(ans(p << 1), ans(p << 1 | 1)),
	    max(lm(p << 1 | 1) + mx(p << 1), rm(p << 1) + mx(p << 1 | 1)));
	mn(p) = min(mn(p << 1), mn(p << 1 | 1));
	mx(p) = max(mx(p << 1), mx(p << 1 | 1));
	lm(p) = max(max(lm(p << 1), lm(p << 1 | 1)), mx(p << 1 | 1) - 2LL * mn(p << 1));
	rm(p) = max(max(rm(p << 1), rm(p << 1 | 1)), mx(p << 1) - 2LL * mn(p << 1 | 1));
}
void spread(int p) {
	if(tag(p)) {
		mn(p << 1) += tag(p); mn(p << 1 | 1) += tag(p);
		mx(p << 1) += tag(p); mx(p << 1 | 1) += tag(p);
		lm(p << 1) -= tag(p); lm(p << 1 | 1) -= tag(p);
		rm(p << 1) -= tag(p); rm(p << 1 | 1) -= tag(p);
		tag(p << 1) += tag(p); tag(p << 1 | 1) += tag(p);
		tag(p) = 0;
	}
}
void build(int p, int l, int r) {
	l(p) = l; r(p) = r;
	if(l == r) {
		mn(p) = mx(p) = d[euler[l]];
		lm(p) = -d[euler[l]]; rm(p) = -d[euler[l]];
		ans(p) = 0;
		return ;
	}
	int mid = (l + r) >> 1;
	build(p << 1, l, mid);
	build(p << 1 | 1, mid + 1, r);
	update(p);
}
void change(int p, int l, int r, LL c) {
	if(l <= l(p) && r >= r(p)) {
		mx(p) += c; mn(p) += c;
		lm(p) -= c; rm(p) -= c;
		tag(p) += c;
		return ;
	}
	spread(p);
	int mid = (l(p) + r(p)) >> 1;
	if(l <= mid) change(p << 1, l, r, c);
	if(r > mid) change(p << 1 | 1, l, r, c);
	update(p);
}
int main() {
	scanf("%d%d%lld", &n, &q, &maxw);
	for(int i = 1; i < n; i ++ ) {
		scanf("%d%d%lld", &u[i], &v[i], &w[i]);
		add(u[i], v[i], w[i]);
		add(v[i], u[i], w[i]);
	}
	memset(l, 0x3f, sizeof l); memset(r, 0xcf, sizeof r);
	dfs(1, 0);
	for(int i = 1; i <= rk; i ++ ) {
		l[euler[i]] = min(l[euler[i]], i);
		r[euler[i]] = max(r[euler[i]], i);
	}
	build(1, 1, rk);
	LL lstans = 0;
	for(int i = 1; i <= q; i ++ ) {
		scanf("%lld%lld", &DD, &EE);
		DD = (DD + lstans) % (1LL * (n - 1));
		EE = (EE + lstans) % maxw;
		int U = u[DD + 1], V = v[DD + 1];
		if(dep[U] < dep[V]) swap(U, V);
		LL del = EE - w[DD + 1];
		change(1, l[U], r[U], del);
		w[DD + 1] = EE;
		lstans = ans(1);
		printf("%lld\n", lstans);
	}
	return 0;
}
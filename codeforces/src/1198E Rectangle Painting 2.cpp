//
// Created by Psy.C on 2026/12/26.
//

/**
真正学会的起点..
把所有矩形的 左边-1, 左边, 左边+1, 右边-1, 右边, 右边+1 的 X 坐标和 Y 坐标全部收集、排序、去重 → Xs[]、Ys[]。
这样相邻离散点之间的"线段"才是有意义的横线/竖线，用于建图。
左部节点 1..Xp 代表 X 方向的离散线段，连向源点 S，容量为该段实际长度（Xs[i+1]-Xs[i]，至少为1）。
右部节点 Xp+1..Xp+Yp 代表 Y 方向的离散线段，连向汇点 T，容量为其实际长度。
这里边权（容量）就是该直线的长度——因为问题求的是总长度最小（即最小代价覆盖）
对每个矩形，把它覆盖到的所有 X 离散段和覆盖到的所有 Y 离散段两两相连，容量设为 INF（无穷大）‍。
hdd[][] 用来去重，避免同一对 (X,Y) 重复连多条边。
INF = 2000000000009 充分大，保证这些边不会被割掉（只会被"逻辑上排斥"）
这是 Dinic 算法：bfs 构建层次图，dfs 找增广路增流，循环直到没有增广路。
根据最大流 - 最小割定理，ans = 最大流值 = 最小割容量。
割的含义：

割掉某条 X 线段 → 表示"选这条竖线"（付出其长度代价）。
割掉某条 Y 线段 → 表示"选这条横线"（付出其长度代价）。
INF 边不会被割，所以每个矩形（由 X、Y 组合而成）‍至少有一条入射边被割，从而保证每个矩形都被覆盖。
所以最小割容量 = 用横竖线覆盖所有矩形的最小总长度 = 答案。

*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
#define int long long
#define INF 2000000000009ll
using namespace std;

constexpr int N = 705;

int n,m,s=1,cnt=1,t,Xl[N],Xh[N],Xp,Yl[N],Yh[N],Yp;
int Xs[N],Ys[N],hdd[N][N],ans;

int hd[N],st[N],dep[N];
struct eg{int to,nxt,qz;}edge[N*N];
void ae(int u,int v,int w) {
    edge[++cnt].to=v;edge[cnt].qz=w;
    edge[cnt].nxt=hd[u];hd[u]=cnt;
}
void bae(int u,int v,int w){ae(u,v,w);ae(v,u,0);}
bool bfs(){
	memset(dep,0,sizeof(dep));
	queue<int> q;q.push(s);
	dep[s]=1;
	while(q.size()){
		int u=q.front();q.pop();
        for(int i=hd[u];i;i=edge[i].nxt) {
        	if(edge[i].qz<=0) continue;
        	int v=edge[i].to;
        	if(dep[v]) continue;dep[v]=dep[u]+1;
        	if(v==t){return true;}
        	q.push(v);
        }
	}
	return false;
}
int dfs(int u,int sm){
	if(u==t) return sm;
	int result=0;
    for(int i=st[u];i;i=edge[i].nxt) {
        st[u]=i;
        if(edge[i].qz<=0) continue;
		int v=edge[i].to;
        if(dep[v]!=dep[u]+1) continue;
        int res=dfs(v,min(sm,edge[i].qz));
        if(!res) dep[v]=0;
        edge[i].qz-=res;edge[i^1].qz+=res;
        result+=res;sm-=res;
        if(!sm) break;
    }
    return result;
}
signed main(){
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	cin>>n>>m;s=700,t=701;
	for(int i=1;i<=m;i++){
		cin>>Xl[i]>>Yl[i]>>Xh[i]>>Yh[i];
		Xs[i*6-5]=Xl[i]-1,Xs[i*6-4]=Xl[i],Xs[i*6-3]=Xl[i]+1;
		Xs[i*6-2]=Xh[i]-1,Xs[i*6-1]=Xh[i],Xs[i*6-0]=Xh[i]+1;
		Ys[i*6-5]=Yl[i]-1,Ys[i*6-4]=Yl[i],Ys[i*6-3]=Yl[i]+1;
		Ys[i*6-2]=Yh[i]-1,Ys[i*6-1]=Yh[i],Ys[i*6-0]=Yh[i]+1;
	}
	sort(Xs+1,Xs+m*6+1);Xp=unique(Xs+1,Xs+m*6+1)-Xs-1;
	sort(Ys+1,Ys+m*6+1);Yp=unique(Ys+1,Ys+m*6+1)-Ys-1;
	for(int i=1;i<=Xp;i++) bae(s,i,max(1ll,Xs[i+1]-Xs[i]));
	for(int i=1;i<=Yp;i++) bae(i+Xp,t,max(1ll,Ys[i+1]-Ys[i]));
	for(int i=1;i<=m;i++){//把矩形的边界坐标映射回离散化后的下标
		Xl[i]=lower_bound(Xs+1,Xs+Xp+1,Xl[i])-Xs;
		Xh[i]=lower_bound(Xs+1,Xs+Xp+1,Xh[i])-Xs;
		Yl[i]=lower_bound(Ys+1,Ys+Yp+1,Yl[i])-Ys;
		Yh[i]=lower_bound(Ys+1,Ys+Yp+1,Yh[i])-Ys;
		for(int X=Xl[i];X<=Xh[i];X++)
		for(int Y=Yl[i];Y<=Yh[i];Y++){
			if(hdd[X][Y]++) continue;
			bae(X,Y+Xp,INF);
		}
	}
	while(bfs()){
	    memcpy(st,hd,sizeof(hd));
		ans+=dfs(s,INF);
	}
	cout<<ans;
	return 0;
}
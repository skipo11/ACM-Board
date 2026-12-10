//ZJUT Problems Judge
//Status:Accepted
//Time: 2000ms Memory: ~MB Lang: C++ Author: skipo
#include <algorithm>
#include <bitset>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <deque>
#include <map>
#include <iostream>
#include <queue>
#include <set>
#include <stack>
#include <vector>
#include <array>
#include <unordered_map>
#include <numeric>
#include <functional>
#include <iomanip>
#include <chrono>
#include <random>
#include <sstream>
#include <climits>
#define ll long long
#define int ll
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define pii std::pair<int,int>
#define qchong(a) std::sort(all(a)),a.erase(std::unique(all(a)), a.end());
#define debug(a) for(int x:a) std::cout<<x<<" "; std::cout<<std::endl;
int MOD=998244353; //必须是质数,如998244353
const int INF=4e18;
//__builtin_clzll(x) //求前导零个数
//------------------
int gcd(int a,int b)
{return b==0?a:gcd(b,a%b);}
//------------------
ll qpow(ll a,ll b) //有的题目请去掉%MOD
{
	if(b==0) return 1;
	if(b==1) return a;
	if(b&1) return qpow(a,b-1)*a%MOD;//
	ll half=qpow(a,b/2);
	return half*half%MOD;//
}
ll inv(ll a, ll p){return qpow(a,p-2);} //逆元
//----------------------------------------------------
void solve() 
{
	int n,sum=0; std::cin>>n;
	std::vector<int> a(n);
	for(int i=0;i<n;i++) 
	{
		std::cin>>a[i];
		if(i&1) sum-=a[i];
		else sum+=a[i];
	}
	int lo=INF,la=INF;
	int best=((n&1)? n-1:n-2); 
	for(int r=0;r<n;r++)
	{
		if(r&1)
		{
			best=std::max(best,2*a[r]+r-lo);
			la=std::min(la,r-2*a[r]);
		}
		else 
		{
			best=std::max(best,r-2*a[r]-la);
			lo=std::min(lo,2*a[r]+r);
		}
	}
	std::cout<<sum+best<<std::endl;
}
signed main()
{
	std::ios::sync_with_stdio(false);
	std::cin.tie(NULL);
	//factor(); //预处理找每个数的全部质因数-300
	//init(1000005);//-208
	int T=1;
	std::cin>>T;
	while(T--) solve();
	return 0;
}
/*
1.前缀和  
-在讨论子句段的 XOR 时，可以可以前缀 XOR;
-[l,r]的前缀和为pre[r]-pre[l-1]; 
//factor(); //预处理找每个数的全部质因数-300
//init(1000005);-208
2.双指针匹配时要在匹配成功后移动指针 
3. 下界思维
4.按最小值分组
5.单调栈触发条件
6.交替取数博弈（数量比较）
7.二分答案（单调判定函数）
8.树上交替符号 DP（dp[v][2]）
9.暴力 "枚举所有可能的中间值" ≠ "枚举数组里出现的值"
10.并查集
11.双指针
12.模拟按步考虑/换角度
13.组合数学
14.值域小就mask状态 DP -2294D
15.数论-预处理质数范围要足够大 -2104D
16.位运算
-OR 和 / AND 和 最大化 --> OR ≤ a+b（上界）+取等要 a&b=0 --> 构造互补配对（和为 2^m−1）//引理 x+y=(x & y)+(x ∣ y)
*/

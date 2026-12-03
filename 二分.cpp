// 二分查找：找目标值第一次出现的位置
#include<bits/stdc++.h>
using namespace std;
int main(){
	long long n,m;
	cin>>n>>m;
	vector<long long>a(n+1);
	for(long long i=0;i<n;i++){
		cin>>a[i];
	}
	long long x;
	for(long long j=0;j<m;j++){
		long long l=0;
		long long r=n-1;
		cin>>x;
		long long ans=-1;
		while(l<=r){
			long long mid=(r-l)/2+l;
			if(x>a[mid]){        // 目标在右半区
				l=mid+1;
			}
			if(x<a[mid]){        // 目标在左半区
				r=mid-1;
			}
			if(x==a[mid]){       // 找到，继续往左找第一个位置
				ans=mid+1;
				r=mid-1;
			}
		}
		cout<<ans<<" ";
	}
	return 0;
}



#include<bits/stdc++.h>
using namespace std;
const int INF=0x3f3f3f3f;
int a[105],s[105];
int dp[105][55];
int main(){
    int n,m;
    cin>>n>>m;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        s[i]=s[i-1]+a[i];    // 前缀和
    }
    for(int i=1;i<=n;i++){
        dp[i][1]=s[i];       // 分成 1 段，就是前 i 个数的和
    }
    for(int j=2;j<=m;j++){
        for(int i=j;i<=n;i++){
            dp[i][j]=INF;
            for(int k=j-1;k<i;k++){
                // 前 k 个分 j-1 段，k+1~i 单独成一段
                int temp=max(dp[k][j-1],s[i]-s[k]);
                dp[i][j]=min(dp[i][j],temp);
            }
        }
    }
    cout<<dp[n][m]<<endl;
    return 0;
}


// 最小 m 段和（二分答案）
#include<bits/stdc++.h>
using namespace std;
long long n,m;
vector<long long>a(105);
// 判断每段和不超过 limit 时，能否分成不超过 m 段
bool check(long long limit){
	long long cnt=1;
	long long sum=0;
	for(long long i=1;i<=n;i++){
		if(sum+a[i]<=limit){
			sum+=a[i];
		}else{
			cnt++;
			sum=a[i];
		}
	}
	return cnt<=m;
}
int main(){
	cin>>n>>m;
	long long l=0;
	long long r=0;
	for(long long i=1;i<=n;i++){
		cin>>a[i];
		l=max(l,a[i]);   // 下界：最大单个元素
		r+=a[i];         // 上界：所有元素之和
	}
	while(l<r){
		long long mid=(r-l)/2+l;
		if(check(mid)){
			r=mid;       // 可行，尝试更小
		}else{
			l=mid+1;     // 不可行，增大
		}
	}
	cout<<l<<endl;
	return 0;
}


// 跳石头：二分最大最小距离
// https://www.luogu.com.cn/problem/P2678
#include<bits/stdc++.h>
using namespace std;
long long L,N,M;
vector<long long>a(50005);
// 相邻石头距离不小于 limit 时，需要搬走的石头数是否 <= M
bool check(long long limit){
	long long cnt=0;
	long long last=0;
	for(long long i=1;i<=N;i++){
		if(a[i]-last<limit){
			cnt++;           // 距离太小，搬走这块
		}else{
			last=a[i];       // 保留，更新上一块位置
		}
	}
	if(L-last<limit){
		cnt++;               // 终点也要判断
	}
	return cnt<=M;
}
int main(){
	cin>>L>>N>>M;
	long long l=1;
	long long r=L;
	for(long long i=1;i<=N;i++){
		cin>>a[i];
	}
	while(l<r){
		long long mid=(r-l+1)/2+l;   // 向上取整，求最大值
		if(check(mid)){
			l=mid;         // 可行，尝试更大
		}else{
			r=mid-1;
		}
	}
	cout<<l<<endl;
	return 0;
}



//割树，n棵树排成一排，m为所需要的木材高度，输入n，m，输入每棵树高度，输出获得m的锯片的最高高度。
（求满足条件的最大值）
https://www.luogu.com.cn/problem/P1873

#include<bits/stdc++.h>
using namespace std;
const long long  N=1000010;
long long n,m,h[N];
bool check(long long limit){
	long long sum=0;
	for(long long i=1;i<=n;i++){
		if(h[i]>limit){
			sum+=h[i]-limit;
		}
	}
	return sum>=m;
}
int main(){
	cin>>n>>m;
	long long l=0,r=0;
	for(long long i=1;i<=n;i++){
		cin>>h[i];
		r=max(r,h[i]);
	}
	while(l<r){
		long long mid=(r-l+1)/2+l;
		if(check(mid)){
			l=mid;
		}else{
			r=mid-1;
		}
	}
	cout<<l<<endl;
	return 0;
}



//割绳子，输入N条绳子，切割成k条绳子，输入每条绳子的长度，输出这k条绳子中最长能有多长。
（求满足条件的最大值）

https://www.luogu.com.cn/problem/P1577
#include<bits/stdc++.h>
using namespace std;
const long long N=10005;
double len[N];
long long n,k;
bool check(double x){
	//判断每段长x时，段数是否大于等于k
	long long cnt=0;
	for(long long i=1;i<=n;i++){
		cnt+=(long long)(len[i]/x);
		//**`(int)(a[i]/x)`**：直接取整，就是这条绳子能切出的整数段数。
	}
	return cnt>=k;
}
int main(){
	cin>>n>>k;
	double l=0,r=0;
	for(long long i=1;i<=n;i++){
		cin>>len[i];
		r=max(r,len[i]);
	}
	for(long long i=1;i<=100;i++){
		//**浮点二分不用 `while(l<r)`**：浮点数很难相等，固定循环 100 次，区间每次减半，精度足够。
	double mid=(l+r)/2;
		if(check(mid)){
			l=mid;
		}else{
			r=mid;
		}
	}
	l=floor(l*100)/100;
	//**`floor(l*100)/100`**：题目是「直接舍掉」不是四舍五入，先截断到 2 位再输出。
	printf("%.2f",l);
	return 0;
}


//P2440 木材加工（切绳子换成整数的同款题目）
//https://www.luogu.com.cn/problem/P2440
输入n个木材，要切成k段相同>=1cm的，输出每段的最长长度
#include<bits/stdc++.h>
using namespace std;
const long long N=100005;
long long n,k;
long long len[N];
bool check(long long x){
	long long sum=0;
	for(long long i=1;i<=n;i++){
		sum+=len[i]/x;
	}
	return sum>=k;
}
int main(){
	cin>>n>>k;
	long long l=1,r=0;    
	for(long long i=1;i<=n;i++){
		cin>>len[i];
		r=max(r,len[i]);
	}
	if(!check(1)){
		cout<<"0"<<endl;
		return 0;
	}//若1cm的小段都切不出来，输出0
	while(l<r){
		long long mid=(r-l+1)/2+l;
		if(check(mid)){
			l=mid;
		}else{
			r=mid-1;
		}
	}
	cout<<l<<endl;
	return 0;
}


//进击的奶牛
//n间屋子，m个牛
//https://www.luogu.com.cn/problem/P1824
//放牛，长度为n的数组房子，先默认第一个牛放进去，再2++，检查此房子和last的距离是否>limit，若是，则cnt++，cnt>=m牛数的时候证明房子够m个牛住；
#include<bits/stdc++.h>
using namespace std;
const long long N=100005;
long long n,m;
long long len[N];
bool check(long long limit){
	long long cnt=1;
	long long last=len[1];
	for(long long i=2;i<=n;i++){
	if((len[i]-last)>=limit){
		cnt++;
		last=len[i];
	}
	}
	return cnt>=m;
}
int main(){
	cin>>n>>m;
	long long l=1;
	for(long long i=1;i<=n;i++){
		cin>>len[i];
	}
	sort(len+1,len+1+n);
	long long r=len[n]-len[1];
while(l<r){
		long long mid=(r-l+1)/2+l;
		if(check(mid)){
			l=mid;
		}else{
			r=mid-1;
		}
	}
	cout<<l<<endl;
	return 0;
}

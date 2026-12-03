//#include<bits/stdc++.h>
//using namespace std;
//int main(){
//	long long n,m;
//	cin>>n>>m;
//	vector<long long>a(n+1);
//	for(long long i=0;i<n;i++){
//		cin>>a[i];
//	}
//	long long x;
//	for(long long j=0;j<m;j++){
//		long long l=0;
//		long long r=n-1;
//		cin>>x;
//		long long ans=-1;
//		while(l<=r){
//		long long mid=(r-l)/2+l;
//		if(x>a[mid]){
//			l=mid+1;
//		}
//		if(x<a[mid]){
//			r=mid-1;
//		}
//		if(x==a[mid]){
//			ans=mid+1;
//			r=mid-1;
//		}
//	}
//		cout<<ans<<" ";
//}
//	
//	return 0;
//}





////最小m子段和（二分）
//#include<bits/stdc++.h>
//using namespace std;
//long long n,m;
//vector<long long>a(105);
//bool check(long long limit){
//	long long cnt=1;
//	long long sum=0;
//	for(long long i=1;i<=n;i++){
//		if(sum+a[i]<=limit){
//			sum+=a[i];
//		}else{
//			cnt++;
//			sum=a[i];
//		}
//	}
//	return cnt<=m;
//}
//int main(){
//	cin>>n>>m;
//	long long l=0;
//	long long r=0;
//	for(long long i=1;i<=n;i++){
//		cin>>a[i];
//		l=max(l,a[i]);
//		r+=a[i];
//	}
//	while(l<r){
//		long long mid=(r-l)/2+l;
//		if(check(mid)){
//			r=mid;
//		}else{
//			l=mid+1;
//		}
//	}
//	cout<<l<<endl;
//	return 0;
//}



#include<bits/stdc++.h>
using namespace std;
long long L,N,M;
vector<long long>a(50005);
bool check(long long limit){
	long long cnt=0;
	long long last=0;
	for(long long i=1;i<=N;i++){
		if(a[i]-last<limit){
			cnt++;
		}else{
			last=a[i];
		}
	}
	if(L-last<limit){
		cnt++;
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

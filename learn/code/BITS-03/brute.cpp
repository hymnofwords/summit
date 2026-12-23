#include <algorithm>
#include <iostream>
#include <vector>
#include <bit>
int main(){
 int n,k,t;std::cin>>n>>k>>t;std::vector<int>a(n);for(int&x:a)std::cin>>x;
 int best=0;for(int mask=0;mask<256;++mask){int c=0;for(int x:a)c+=((x&mask)==mask);if(c>=k)best=mask;}
 long long ors=0,ands=0,sum=0,pairs=0;
 for(int i=0;i<n;++i){int o=0,b=255;for(int j=i;j<n;++j){o|=a[j];b&=a[j];ors+=o==t;ands+=b==t;if(j>i){sum+=a[i]^a[j];pairs+=(a[i]^a[j])==t;}}}
 std::cout<<best<<' '<<ors<<' '<<ands<<' '<<sum<<' '<<pairs<<'\n';
 std::vector<int>d(201);d[0]=1;for(int x:a)for(int s=200;s>=x;--s)d[s]|=d[s-x];for(int x:d){std::cout<<x;}std::cout<<'\n';
 long long rec=0;for(int i=0;i<n;++i)for(int j=0;j<i;++j)for(int x=0;x<8;++x)for(int y=0;y<x;++y){int m=(1<<x)|(1<<y);rec+=((a[i]&m)==m)&&((a[j]&m)==m);}
 int h=0;for(int x=0;x<8;++x)h+=((a.front()>>x)&1)!=((a.back()>>x)&1);
 std::cout<<rec<<' '<<h<<'\n';
}
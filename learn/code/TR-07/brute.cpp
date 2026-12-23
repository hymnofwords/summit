#include <iostream>
#include <vector>
using I64=long long;
int main(){
    int n,q;std::cin>>n>>q;std::vector<int>p(n,-1);
    for(int v=1;v<n;++v)std::cin>>p[v];
    std::vector<I64>a(n);for(auto&x:a)std::cin>>x;
    auto desc=[&](int u,int v){while(v!=-1&&v!=u)v=p[v];return v==u;};
    while(q--){int z,u,v;I64 d;std::cin>>z>>u;
        if(z==3||z==4){if(z==3)std::cin>>d;I64 sum=0;for(int x=0;x<n;++x)if(desc(u,x)){if(z==3)a[x]+=d;else sum+=a[x];}if(z==4)std::cout<<sum<<'\n';continue;}
        std::cin>>v;if(z==1||z==7)std::cin>>d;int c=u;while(!desc(c,v))c=p[c];
        if(z==5){std::cout<<c<<'\n';continue;}
        std::vector<int>nodes;for(int x=u;x!=c;x=p[x])nodes.push_back(x);for(int x=v;x!=c;x=p[x])nodes.push_back(x);
        if(z==1||z==2)nodes.push_back(c);
        I64 sum=0;for(int x:nodes){if(z==1||z==7)a[x]+=d;else sum+=a[x];}
        if(z==2||z==6)std::cout<<sum<<'\n';
    }
}
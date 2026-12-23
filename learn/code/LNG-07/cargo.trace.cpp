#include <iostream>
using namespace std;

int main(){
    int n,c;cin>>n>>c;int k=0;
    cout<<"| Position | Weight | Action | Loaded | Free | Next |\n|---|---|---|---|---|---|\n";
    for(int i=1;i<=n;++i){
        int w;cin>>w;bool stop=w==0||w>c;
        if(w>0&&!stop){++k;c-=w;}
        cout<<"| "<<i<<" | "<<w<<" | "<<(stop?"break":w<0?"continue":"load")<<" | "<<k<<" | "<<c<<" | "<<(stop?"exit":"update")<<" |\n";
        if(stop)break;
    }
}

#include <iostream>
using namespace std;

int main(){
    int n;cin>>n;long long t=0;int k=0,l=0,h=0;bool z=false,a=true;
    cout<<"| Value | Safe count | Sum | Min | Max | Any zero | All safe |\n|---|---|---|---|---|---|---|\n";
    for(int i=0;i<n;++i){
        int x;cin>>x;t+=x;if(!i||x<l)l=x;if(!i||x>h)h=x;
        bool ok=0<=x&&x<=10;if(ok)++k;z=z||x==0;a=a&&ok;
        cout<<"| "<<x<<" | "<<k<<" | "<<t<<" | "<<l<<" | "<<h<<" | "<<z<<" | "<<a<<" |\n";
    }
}

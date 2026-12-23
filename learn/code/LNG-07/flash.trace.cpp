#include <iostream>
using namespace std;

int main(){
    int a,d,b,n=0;cin>>a>>d>>b;
    cout<<"| time | Pass test? | Print | Count after | Next time |\n|---|---|---|---|---|\n";
    int t=a;
    for(;t<b;t+=d){
        ++n;
        cout<<"| "<<t<<" | yes | "<<t<<" | "<<n<<" | "<<t+d<<" |\n";
    }
    cout<<"| "<<t<<" | no | END "<<n<<" | "<<n<<" | stop |\n";
}

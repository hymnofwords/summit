#include <iostream>
using namespace std;

int main(){
    long long x;cin>>x;int w=1,t=0;
    cout<<"| Before | Digit | Weight | Add | Total | Left |\n|---|---|---|---|---|---|\n";
    do{
        int d=x%10;t+=d*w;
        cout<<"| "<<x<<" | "<<d<<" | "<<w<<" | "<<w*d<<" | "<<t<<" | "<<x/10<<" |\n";
        x/=10;w=4-w;
    }while(x);
}

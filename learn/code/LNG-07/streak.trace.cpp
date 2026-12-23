#include <iostream>
using namespace std;

int main(){
    int n,g;cin>>n>>g;int run=0,best=0,start=0,wrong=0;
    cout<<"| Day | Score | Old run | New run | Best | Start | Start with >= bug |\n|---|---|---|---|---|---|---|\n";
    for(int day=1;day<=n;++day){
        int x;cin>>x;int old=run;
        if(x>=g)++run;else run=0;
        if(run>=best)wrong=day-run+1;
        if(run>best){best=run;start=day-run+1;}
        cout<<"| "<<day<<" | "<<x<<" | "<<old<<" | "<<run<<" | "<<best<<" | "<<start<<" | "<<wrong<<" |\n";
    }
}

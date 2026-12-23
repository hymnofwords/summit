#include <iostream>
#include <sstream>
#include "selection.hpp"
int main(int argc,char** argv) {
    if(argc!=1) return 1;
    int mode; std::cin>>mode; (void)argv;
    if(mode==1){
        std::vector<Value>a={9,4,7,4,2,8,4};
        auto [lo,hi]=partition3(a,0,7,7);
        std::cout<<"| Pivot | Smaller count | Equal count | Larger count |\n|---|---|---|---|\n| 7 | "<<lo<<" | "<<hi-lo<<" | "<<7-hi<<" |\n";
        auto [lo2,hi2]=partition3(a,0,lo,4);
        std::cout<<"| 4 | "<<lo2<<" | "<<hi2-lo2<<" | "<<lo-hi2<<" |\n";
    } else if(mode==2) {
        std::vector<Value>a={12,6,10,2,6,20};
        auto lower=library_select(a,2);
        auto upper=library_select(a,3);
        std::cout<<"| Lower median | Upper median |\n|---|---|\n| "<<lower<<" | "<<upper<<" |\n";
    } else if(mode==3){
        std::vector<Value>a={15,6,13,2,11,1,9,17,3,8,20,4,12,7,10};
        std::cout<<"| Requested rank | Selected value |\n|---|---|\n";
        for(int k:{1,9,11}){auto b=a;std::cout<<"| "<<k<<" | "<<deterministic(b,0,15,k-1)<<" |\n";}
    } else {
        std::cout<<"| Stream prefix length | Third smallest |\n|---|---|\n";
        std::vector<Value>a={8,2,6,4,1,9,4};
        for(int len=3;len<=7;++len){
            std::ostringstream os;for(int i=0;i<len;++i)os<<a[i]<<' ';
            std::istringstream in(os.str());
            std::cout<<"| "<<len<<" | "<<stream_select(in,len,3)<<" |\n";
        }
    }
}

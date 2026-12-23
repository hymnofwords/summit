#include <iostream>
#include "routes.hpp"
bool verify(int r,int c,int start,const std::vector<int>&p){
    if(p.size()!=static_cast<std::size_t>(r*c)||p[0]!=start)return false;
    std::vector<bool>seen(r*c);
    for(std::size_t i=0;i<p.size();++i){
        int u=p[i];if(u<0||u>=r*c||seen[u])return false;seen[u]=true;
        if(i){int v=p[i-1],a=std::abs(u/c-v/c),b=std::abs(u%c-v%c);if(a*b!=2)return false;}
    }
    return true;
}
int main(){
    for(int i=0;i<64;++i){auto p=knight_tour(8,8,i);if(!p||!verify(8,8,i,*p))return 1;}
    auto p=knight_tour(1,1,0);if(!p||!verify(1,1,0,*p))return 1;
    if(knight_tour(4,4,0)||knight_tour(5,5,1))return 1;
    std::cout<<"64 starts and 3 boundary cases PASS\n";
}
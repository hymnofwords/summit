#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    int n,k; std::cin>>n>>k;
    std::vector<long long> a(n);
    for(auto& x:a) std::cin>>x;
    std::sort(a.begin(),a.end());
    for(int j=0;j<4;++j) std::cout<<a[k-1]<<(j==3?'\n':' ');
}

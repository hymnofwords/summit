#include <iostream>
#include <vector>
#include <limits>
// [region oracle]
long long brute(const std::vector<long long>& a) {
    long long best=std::numeric_limits<long long>::lowest();
    for(std::size_t l=0;l<a.size();++l) {
        long long sum=0;
        for(std::size_t r=l;r<a.size();++r) {
            sum+=a[r];if(sum>best)best=sum;
        }
    }
    return best;
}
// [endregion]
int main(){int n;std::cin>>n;std::vector<long long>a(n);for(auto&x:a)std::cin>>x;std::cout<<brute(a)<<'\n';}

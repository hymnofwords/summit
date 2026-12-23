#include <iostream>
#include "mono.hpp"
int main(){int n,k;std::cin>>n>>k;std::vector<I64>a(n),h(n);for(auto&x:a)std::cin>>x;for(int i=0;i<n;++i)h[i]=std::max(0LL,a[i]);
 for(int x:previous_smaller(a)){std::cout<<x<<' ';}std::cout<<'\n';
 for(int x:next_greater(a)){std::cout<<x<<' ';}std::cout<<'\n';
 std::cout<<histogram(h)<<'\n';auto w=window_min(a,k);for(auto x:w){std::cout<<x<<' ';}std::cout<<'\n';
 MinQueue q;for(int i=0;i<n;++i){q.push(a[i]);if(i+1>=k){std::cout<<q.min()<<':'<<q.pop()<<' ';}}std::cout<<'\n';
 std::cout<<max_jump_score(a,k)<<'\n';
 std::vector<std::vector<int>> grid(3,std::vector<int>(n));for(int i=0;i<3;++i)for(int j=0;j<n;++j)grid[i][j]=a[j]>=i;
 std::cout<<grid_rectangle(grid)<<'\n';
}
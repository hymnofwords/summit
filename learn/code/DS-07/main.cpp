#include <iostream>
#include "range.hpp"
int main(){int n,q;std::cin>>n>>q;std::vector<I64>a(n);for(auto&x:a)std::cin>>x;
 auto p=prefix_sums(a);SparseMin s(a);Fenwick f(n),freq(n);f.build(a);
 for(int i=0;i<n;++i)freq.add(i,std::max(0LL,a[i]));
 std::cout<<inversions(a)<<'\n';
 while(q--){int l,r,idx;I64 d,k;std::cin>>l>>r>>idx>>d>>k;
 std::cout<<static_sum(p,l,r)<<' '<<s.query(l,r)<<' '<<f.range(l,r)<<' '<<freq.kth(k)<<'\n';f.add(idx,d);}}

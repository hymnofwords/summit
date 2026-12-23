#pragma once
#include <algorithm>
#include <cmath>
#include <numeric>
#include <vector>
using I64=long long;
// [region slope]
template<class F> I64 discrete_convex_min(I64 l,I64 r,F f) {
    while(l<r) {
        I64 m=std::midpoint(l,r);
        if(f(m)<=f(m+1)) r=m;
        else l=m+1;
    }
    return l;
}
// [endregion]
// [region ternary_int]
template<class F> I64 ternary_integer(I64 l,I64 r,F f) {
    while(r-l>3) {
        I64 m1=l+(r-l)/3,m2=r-(r-l)/3;
        if(f(m1)>f(m2)) l=m1+1;
        else if(f(m1)<f(m2)) r=m2-1;
        else {l=m1;r=m2;}
    }
    I64 best=l;
    for(I64 x=l;x<r;) {++x;if(f(x)<f(best))best=x;}
    return best;
}
// [endregion]
// [region ternary_real]
template<class F> double ternary_real(double l,double r,F f) {
    for(int i=0;i<120;++i) {
        double m1=l+(r-l)/3,m2=r-(r-l)/3;
        if(f(m1)>f(m2)) l=m1;
        else if(f(m1)<f(m2)) r=m2;
        else {l=m1;r=m2;}
    }
    return std::midpoint(l,r);
}
// [endregion]
// [region golden]
template<class F> double golden(double l,double r,F f) {
    const double q=(std::sqrt(5.0)-1)/2;
    double x=r-q*(r-l),y=l+q*(r-l),fx=f(x),fy=f(y);
    for(int i=0;i<120;++i) {
        if(fx<=fy) {
            r=y;y=x;fy=fx;x=r-q*(r-l);fx=f(x);
        } else {
            l=x;x=y;fx=fy;y=l+q*(r-l);fy=f(y);
        }
    }
    return std::midpoint(l,r);
}
// [endregion]
// [region median]
I64 absolute_cost(std::vector<I64> a) {
    std::nth_element(a.begin(),a.begin()+a.size()/2,a.end());
    I64 x=a[a.size()/2],ans=0;
    for(I64 v:a)ans+=std::abs(v-x);
    return ans;
}
// [endregion]
// [region mean]
long double squared_center(const std::vector<I64>& a) {
    long double s=0;
    for(I64 x:a)s+=x;
    return s/a.size();
}
// [endregion]

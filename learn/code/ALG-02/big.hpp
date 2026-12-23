#pragma once
#include <algorithm>
#include <cmath>
#include <complex>
#include <cstdint>
#include <numbers>
#include <stdexcept>
#include <string>
#include <vector>
using I64=long long;
using Digits=std::vector<I64>;
// [region representation]
void trim(Digits& a){while(a.size()>1&&a.back()==0)a.pop_back();}
Digits read_digits(const std::string& s){
    if(s.empty())throw std::invalid_argument("empty integer");
    Digits a;
    for(auto it=s.rbegin();it!=s.rend();++it){
        if(*it<'0'||*it>'9')throw std::invalid_argument("expected decimal digit");
        a.push_back(*it-'0');
    }
    trim(a);return a;
}
std::string print(const Digits& a){
    std::string s;for(auto it=a.rbegin();it!=a.rend();++it)s.push_back(static_cast<char>('0'+*it));
    return s;
}
// [endregion]
// [region add]
Digits add(const Digits& a,const Digits& b){
    Digits c;I64 carry=0;
    for(std::size_t i=0;i<std::max(a.size(),b.size());++i){
        I64 value=carry+(i<a.size()?a[i]:0)+(i<b.size()?b[i]:0);
        c.push_back(value%10);carry=value/10;
    }
    if(carry)c.push_back(carry);
    trim(c);return c;
}
// [endregion]
// [region subtract]
int compare(const Digits& a,const Digits& b){
    if(a.size()!=b.size())return a.size()<b.size()?-1:1;
    for(std::size_t i=a.size();i-->0;)if(a[i]!=b[i])return a[i]<b[i]?-1:1;
    return 0;
}
Digits subtract(const Digits& a,const Digits& b){
    // Requires a >= b, both canonical nonnegative decimal digit vectors.
    Digits c;I64 borrow=0;
    for(std::size_t i=0;i<a.size();++i){
        I64 value=a[i]-(i<b.size()?b[i]:0)-borrow;
        borrow=value<0;
        if(borrow)value+=10;
        c.push_back(value);
    }
    if(borrow)throw std::invalid_argument("negative magnitude");
    trim(c);return c;
}
std::string difference(const Digits& a,const Digits& b){
    return compare(a,b)<0?"-"+print(subtract(b,a)):print(subtract(a,b));
}
// [endregion]
// [region school]
Digits school_coefficients(const Digits&a,const Digits&b){
    Digits c(a.size()+b.size(),0);
    for(std::size_t i=0;i<a.size();++i)
        for(std::size_t j=0;j<b.size();++j)c[i+j]+=a[i]*b[j];
    return c;
}
Digits normalise(Digits c){
    I64 carry=0;
    for(auto& x:c){I64 v=x+carry;x=v%10;carry=v/10;}
    while(carry){c.push_back(carry%10);carry/=10;}
    trim(c);return c;
}
Digits multiply(const Digits& a,const Digits& b){return normalise(school_coefficients(a,b));}
// [endregion]
// [region karatsuba]
Digits karatsuba_equal(const Digits& a,const Digits& b){
    std::size_t n=a.size();
    if(n<=32)return school_coefficients(a,b);
    std::size_t m=n/2;
    Digits al(a.begin(),a.begin()+m),ah(a.begin()+m,a.end());
    Digits bl(b.begin(),b.begin()+m),bh(b.begin()+m,b.end());
    Digits low=karatsuba_equal(al,bl),high=karatsuba_equal(ah,bh);
    for(std::size_t i=0;i<m;++i){al[i]+=ah[i];bl[i]+=bh[i];}
    Digits middle=karatsuba_equal(al,bl);
    Digits c(2*n,0);
    for(std::size_t i=0;i<2*m;++i){
        c[i]+=low[i];
        c[i+m]+=middle[i]-low[i]-high[i];
        c[i+2*m]+=high[i];
    }
    return c;
}
Digits multiply_fast(Digits a,Digits b){
    std::size_t n=1;while(n<std::max(a.size(),b.size()))n*=2;
    a.resize(n);b.resize(n);
    return normalise(karatsuba_equal(a,b));
}
// [endregion]
// [region dft]
using Complex=std::complex<long double>;
std::vector<Complex> transform(const std::vector<Complex>& a,bool inverse){
    std::size_t n=a.size();std::vector<Complex> out(n);
    long double direction=inverse?1:-1;
    for(std::size_t k=0;k<n;++k){
        for(std::size_t j=0;j<n;++j){
            long double angle=direction*2*std::numbers::pi_v<long double>*static_cast<long double>(k)*j/n;
            out[k]+=a[j]*std::polar(1.0L,angle);
        }
        if(inverse)out[k]/=static_cast<long double>(n);
    }
    return out;
}
// Demonstration for tiny inputs; direct transform uses quadratic time.
Digits dft_coefficients(const Digits&a,const Digits&b){
    std::size_t n=a.size()+b.size();
    std::vector<Complex>x(n),y(n);
    for(std::size_t i=0;i<a.size();++i)x[i]=a[i];
    for(std::size_t i=0;i<b.size();++i)y[i]=b[i];
    x=transform(x,false);y=transform(y,false);
    for(std::size_t i=0;i<n;++i)x[i]*=y[i];
    x=transform(x,true);
    Digits result(n);
    for(std::size_t i=0;i<n;++i)result[i]=std::llround(x[i].real());
    return result;
}
// [endregion]

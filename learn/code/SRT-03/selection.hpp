#pragma once
#include <algorithm>
#include <queue>
#include <istream>
#include <random>
#include <vector>
#include <utility>
using Value = long long;
// [region partition]
std::pair<int,int> partition3(std::vector<Value>& a,int l,int r,Value pivot) {
    int low=l, scan=l, high=r;
    while(scan<high) {
        if(a[scan]<pivot) std::swap(a[low++],a[scan++]);
        else if(a[scan]>pivot) std::swap(a[scan],a[--high]);
        else ++scan;
    }
    return {low,high};
}
// [endregion]
// [region quick]
Value quickselect(std::vector<Value>& a,int k,std::mt19937_64& rng) {
    int l=0,r=static_cast<int>(a.size());
    while(true) {
        Value pivot=a[std::uniform_int_distribution<int>(l,r-1)(rng)];
        auto [low,high]=partition3(a,l,r,pivot);
        if(k<low) r=low;
        else if(k>=high) l=high;
        else return pivot;
    }
}
// [endregion]
// [region library]
Value library_select(std::vector<Value>& a,int k) {
    std::nth_element(a.begin(),a.begin()+k,a.end());
    return a[k];
}
// [endregion]
// [region deterministic]
Value deterministic(std::vector<Value>& a,int l,int r,int k) {
    while(r-l>5) {
        int count=0;
        for(int start=l;start<r;start+=5) {
            int end=std::min(start+5,r);
            std::sort(a.begin()+start,a.begin()+end);
            std::swap(a[l+count],a[start+(end-start)/2]);
            ++count;
        }
        Value pivot=deterministic(a,l,l+count,l+count/2);
        auto [low,high]=partition3(a,l,r,pivot);
        if(k<low) r=low;
        else if(k>=high) l=high;
        else return pivot;
    }
    std::sort(a.begin()+l,a.begin()+r);
    return a[k];
}
// [endregion]
// [region stream]
Value stream_select(std::istream& input,int n,int k) {
    std::priority_queue<Value> best;
    for(int i=0;i<n;++i) {
        Value value; input>>value;
        if(static_cast<int>(best.size())<k) best.push(value);
        else if(value<best.top()) {best.pop(); best.push(value);}
    }
    return best.top();
}
// [endregion]
// [region counts]
Value count_select(const std::vector<Value>& sorted_values,const std::vector<unsigned long long>& prefix,unsigned long long rank) {
    auto it=std::lower_bound(prefix.begin(),prefix.end(),rank);
    return sorted_values[it-prefix.begin()];
}
// [endregion]

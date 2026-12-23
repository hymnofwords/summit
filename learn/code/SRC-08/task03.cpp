#include <bits/stdc++.h>
#include "search.hpp"
using namespace std;
int main(){double l,r,c;cin>>l>>r>>c;auto f=[c](double x){return (x-c)*(x-c);};cout<<llround(golden(l,r,f))<<'\n';}
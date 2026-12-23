#include <bits/stdc++.h>
#include "parse.hpp"
using namespace std;
int main(){string s;getline(cin,s);Ast a{{s}};a.run();for(size_t i=0;i<a.nodes.size();++i){auto n=a.nodes[i];if(i)cout<<' ';if(n.op=='n')cout<<n.number;else cout<<n.op;}cout<<'\n';}
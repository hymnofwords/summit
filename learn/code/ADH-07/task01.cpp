#include <bits/stdc++.h>
#include "parse.hpp"
using namespace std;
int main(){string s;getline(cin,s);try{Descent d{{s}};cout<<d.run()<<'\n';}catch(const Error&){cout<<"INVALID\n";}}
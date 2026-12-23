#include <iostream>
#include "parse.hpp"
int main(){std::string e,b,s;std::getline(std::cin,e);std::getline(std::cin,b);std::getline(std::cin,s);
 try{Descent d{{e}};Climb c{{e}};Ast a{{e}};auto x=d.run();auto y=c.run();int root=a.run();std::cout<<x<<' '<<y<<' '<<a.evaluate(root)<<'\n';}catch(const Error&){std::cout<<"INVALID\n";}
 std::cout<<bracket_depth(b)<<' '<<equal_ab(s)<<'\n';}

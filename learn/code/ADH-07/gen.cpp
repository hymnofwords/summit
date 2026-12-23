#include <iostream>
#include <random>
#include <string>
std::string make(std::mt19937_64&g,int d){if(d==0||g()%3==0)return std::to_string(g()%10);if(g()%4==0)return "-("+make(g,d-1)+")";auto l=make(g,d-1),r=make(g,d-1);char op="+-*"[g()%3];return "("+l+op+r+")";}
int main(int argc,char**argv){if(argc!=2)return 1;std::mt19937_64 g(std::stoull(argv[1]));std::string e=make(g,4);if(g()%5==0)e="2+3*4-"+e;if(g()%8==0)e+="+";std::cout<<e<<'\n';std::string b;for(int n=static_cast<int>(g()%15);n>0;--n)b+="()[]{}"[g()%6];if(g()%3==0)b="([{()}])";std::cout<<b<<'\n';std::string s;if(g()%3==0){int n=1+static_cast<int>(g()%6);s=std::string(n,'a')+std::string(n,'b');}else for(int n=static_cast<int>(g()%12);n>0;--n)s+=g()%2?'a':'b';std::cout<<s<<'\n';}

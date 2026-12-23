#include <algorithm>
#include <cctype>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
long long evaluate(const std::string&s){
 std::vector<long long>v;std::vector<char>op;bool atom=true;
 auto prec=[](char c){return c=='~'||c=='#'?3:c=='*'?2:c=='+'||c=='-'?1:0;};
 auto reduce=[&](){char c=op.back();op.pop_back();if(c=='~'||c=='#'){if(v.empty())throw std::runtime_error("missing");if(c=='~')v.back()=-v.back();return;}if(v.size()<2)throw std::runtime_error("missing");auto b=v.back();v.pop_back();auto a=v.back();v.pop_back();v.push_back(c=='+'?a+b:c=='-'?a-b:a*b);};
 for(std::size_t i=0;i<s.size();){
 char c=s[i];if(c==' '){++i;continue;}
 if(std::isdigit(static_cast<unsigned char>(c))){if(!atom)throw std::runtime_error("syntax");long long x=0;while(i<s.size()&&std::isdigit(static_cast<unsigned char>(s[i])))x=10*x+s[i++]-'0';v.push_back(x);atom=false;continue;}
 ++i;
 if(c=='('){if(!atom)throw std::runtime_error("syntax");op.push_back(c);}
 else if(c==')'){if(atom)throw std::runtime_error("syntax");while(!op.empty()&&op.back()!='(')reduce();if(op.empty())throw std::runtime_error("syntax");op.pop_back();atom=false;}
 else if(atom&&(c=='+'||c=='-'))op.push_back(c=='-'?'~':'#');
 else if(!atom&&(c=='+'||c=='-'||c=='*')){while(!op.empty()&&op.back()!='('&&prec(op.back())>=prec(c))reduce();op.push_back(c);atom=true;}
 else throw std::runtime_error("syntax");
 }
 if(atom)throw std::runtime_error("syntax");
 while(!op.empty()){if(op.back()=='(')throw std::runtime_error("syntax");reduce();}
 if(v.size()!=1)throw std::runtime_error("syntax");
 return v[0];
}
int depth(std::string s){int maxd=0,d=0;for(char c:s){d+=(c=='('||c=='['||c=='{')?1:-1;maxd=std::max(maxd,d);}while(!s.empty()){auto old=s;for(auto pair:{"()","[]","{}"}){auto pos=s.find(pair);if(pos!=std::string::npos)s.erase(pos,2);}if(s==old)return -1;}return maxd;}
int main(){std::string e,b,s;std::getline(std::cin,e);std::getline(std::cin,b);std::getline(std::cin,s);
 try{auto x=evaluate(e);std::cout<<x<<' '<<x<<' '<<x<<'\n';}catch(const std::runtime_error&){std::cout<<"INVALID\n";}
 bool good=s.size()>0&&s.size()%2==0;for(std::size_t i=0;i<s.size();++i)good&=s[i]==(i<s.size()/2?'a':'b');std::cout<<depth(b)<<' '<<good<<'\n';}

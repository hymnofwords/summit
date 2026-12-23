#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
std::string clean(std::string s){auto i=s.find_first_not_of('0');return i==std::string::npos?"0":s.substr(i);}
std::string plus_dec(std::string a,std::string b){while(a.size()<b.size())a='0'+a;while(b.size()<a.size())b='0'+b;std::string out;int c=0;for(std::size_t i=a.size();i-->0;){int v=a[i]-'0'+b[i]-'0'+c;out=char('0'+v%10)+out;c=v/10;}if(c)out=char('0'+c)+out;return clean(out);}
std::string minus_dec(std::string a,std::string b){if(a.size()<b.size()||(a.size()==b.size()&&a<b))return "-"+minus_dec(b,a);while(b.size()<a.size())b='0'+b;std::string out;int borrow=0;for(std::size_t i=a.size();i-->0;){int v=a[i]-b[i]-borrow;borrow=v<0;out=char('0'+v+10*borrow)+out;}return clean(out);}
std::string times_dec(const std::string&a,const std::string&b){std::string total="0";for(std::size_t j=0;j<b.size();++j){std::string row;int carry=0;for(std::size_t i=a.size();i-->0;){int v=(a[i]-'0')*(b[j]-'0')+carry;row=char('0'+v%10)+row;carry=v/10;}if(carry)row=char('0'+carry)+row;row.append(b.size()-1-j,'0');total=plus_dec(total,row);}return clean(total);}
int main(){std::string a,b;std::cin>>a>>b;a=clean(a);b=clean(b);auto p=times_dec(a,b);std::cout<<plus_dec(a,b)<<'\n'<<minus_dec(a,b)<<'\n'<<p<<'\n'<<p<<'\n';if(a.size()+b.size()<=30)std::cout<<p<<'\n';else std::cout<<"skip\n";}

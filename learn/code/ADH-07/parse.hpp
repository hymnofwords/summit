#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>
#include <array>
using I64=long long;
struct Error:std::runtime_error{using std::runtime_error::runtime_error;};
// [region lexer]
struct Cursor {
    const std::string& s;
    std::size_t pos=0;
    void spaces(){while(pos<s.size()&&std::isspace(static_cast<unsigned char>(s[pos])))++pos;}
    char peek(){spaces();return pos<s.size()?s[pos]:'\0';}
    bool take(char c){if(peek()!=c)return false;++pos;return true;}
    I64 number(){
        spaces();I64 x=0;
        if(pos==s.size()||!std::isdigit(static_cast<unsigned char>(s[pos])))throw Error("expected digit");
        while(pos<s.size()&&std::isdigit(static_cast<unsigned char>(s[pos]))){
            int d=s[pos++]-'0';
            if(x>(std::numeric_limits<I64>::max()-d)/10)throw Error("literal overflow");
            x=x*10+d;
        }
        return x;
    }
};
I64 apply(char op,I64 a,I64 b) {
    __int128 value;
    if(op=='+')value=static_cast<__int128>(a)+b;
    else if(op=='-')value=static_cast<__int128>(a)-b;
    else if(op=='*')value=static_cast<__int128>(a)*b;
    else throw Error("unsupported operator");
    if(value<std::numeric_limits<I64>::min()||value>std::numeric_limits<I64>::max())throw Error("result overflow");
    return static_cast<I64>(value);
}
// [endregion]
// [region descent]
struct Descent {
    Cursor c;
    I64 factor(){
        if(c.take('+'))return factor();
        if(c.take('-'))return apply('-',0,factor());
        if(c.take('(')){I64 v=expression();if(!c.take(')'))throw Error("missing )");return v;}
        return c.number();
    }
    I64 term(){
        I64 v=factor();
        while(c.take('*'))v=apply('*',v,factor());
        return v;
    }
    I64 expression(){
        I64 v=term();
        for(;;){char op=c.peek();if(op!='+'&&op!='-')return v;c.take(op);v=apply(op,v,term());}
    }
    I64 run(){I64 v=expression();if(c.peek())throw Error("extra input");return v;}
};
// [endregion]
// [region climb]
int precedence(char op){if(op=='+'||op=='-')return 1;if(op=='*')return 2;return -1;}
struct Climb {
    Cursor c;
    I64 atom(){
        if(c.take('+'))return atom();
        if(c.take('-'))return apply('-',0,atom());
        if(c.take('(')){I64 v=expr(1);if(!c.take(')'))throw Error("missing )");return v;}
        return c.number();
    }
    I64 expr(int minimum){
        I64 left=atom();
        for(;;){char op=c.peek();int p=precedence(op);if(p<minimum)return left;c.take(op);
            I64 right=expr(p+1);left=apply(op,left,right);}
    }
    I64 run(){I64 x=expr(1);if(c.peek())throw Error("extra input");return x;}
};
// [endregion]
// [region ast]
struct Node {char op;I64 number;int left,right;};
struct Ast {
    Cursor c;
    std::vector<Node> nodes{};
    int leaf(I64 x){nodes.push_back({'n',x,-1,-1});return static_cast<int>(nodes.size())-1;}
    int binary(char op,int left,int right){nodes.push_back({op,0,left,right});return static_cast<int>(nodes.size())-1;}
    int atom(){
        if(c.take('+'))return atom();
        if(c.take('-')){int zero=leaf(0);int child=atom();return binary('-',zero,child);}
        if(c.take('(')){int root=expr(1);if(!c.take(')'))throw Error("missing )");return root;}
        return leaf(c.number());
    }
    int expr(int min){
        int left=atom();
        for(;;){char op=c.peek();int p=precedence(op);if(p<min)return left;c.take(op);int right=expr(p+1);left=binary(op,left,right);}
    }
    int run(){int root=expr(1);if(c.peek())throw Error("extra input");return root;}
    I64 evaluate(int root) const {
        std::vector<I64> values(nodes.size());
        for(std::size_t i=0;i<nodes.size();++i){
            auto v=nodes[i];values[i]=v.op=='n'?v.number:apply(v.op,values[v.left],values[v.right]);
        }
        return values[root];
    }
};
// [endregion]
// [region grammar]
struct Rule {int result,left,right;};
struct TermRule {int result;char symbol;};
bool cyk(const std::string& s,int nonterminals,int start,const std::vector<Rule>& binary,const std::vector<TermRule>& terminal){
    int n=static_cast<int>(s.size());if(n==0)return false;
    std::vector table(n,std::vector(n+1,std::vector<unsigned char>(nonterminals,0)));
    for(int i=0;i<n;++i)for(auto r:terminal)if(r.symbol==s[i])table[i][i+1][r.result]=1;
    for(int len=2;len<=n;++len)for(int l=0;l+len<=n;++l){
        int right=l+len;
        for(int m=l+1;m<right;++m)for(auto r:binary)
            if(table[l][m][r.left]&&table[m][right][r.right])table[l][right][r.result]=1;
    }
    return table[0][n][start]!=0;
}
bool equal_ab(const std::string& s){
    // S=0, A=1, B=2, C=3; S -> AB | AC; C -> SB.
    return cyk(s,4,0,{{0,1,2},{0,1,3},{3,0,2}},{{1,'a'},{2,'b'}});
}
// [endregion]
// [region brackets]
int bracket_depth(const std::string& s){
    std::vector<char> stack;
    int best=0;
    for(char c:s){
        if(c=='('||c=='['||c=='{'){stack.push_back(c);best=std::max(best,static_cast<int>(stack.size()));}
        else{
            char wanted=c==')'?'(':c==']'?'[':c=='}'?'{':'\0';
            if(!wanted||stack.empty()||stack.back()!=wanted)return -1;
            stack.pop_back();
        }
    }
    return stack.empty()?best:-1;
}
// [endregion]

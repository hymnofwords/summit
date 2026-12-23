#include <iostream>
#include "big.hpp"
int main(){std::string x,y;std::cin>>x>>y;auto a=read_digits(x),b=read_digits(y);
 std::cout<<print(add(a,b))<<'\n'<<difference(a,b)<<'\n'<<print(multiply(a,b))<<'\n'<<print(multiply_fast(a,b))<<'\n';
 if(a.size()+b.size()<=30)std::cout<<print(normalise(dft_coefficients(a,b)))<<'\n';else std::cout<<"skip\n";
}
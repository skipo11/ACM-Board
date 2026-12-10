#include "City.h"
#include <iostream>
#include <string>

City::City()
{
    id=0;
    population=0;
}
City::City(int i,const std::string &n,int p)
{
    id=i;
    setName(n);
    setPopulation(p);
}

void City::setName(const std::string &n)
{
    name=n;
}

void City::show() const
{
    std::cout<<"["<<id<<"] "<<name;
    if(population>0) std::cout<<"(人口 "<<population<<" 万)";
    std::cout<<std::endl;
}
#ifndef CITY_H //头文件保护
#define CITY_H

#include <string>
class City
{
private:
    std::string name;
    int id; //唯一
    int population;
public:
    City();
    City(int id,const std::string &name,int population=0);

    int getId() const {return id;}
    void setId(int v) {id=v;}

    const std::string &getName() const {return name;}
    void setName(const std::string &name);

    int getPopulation() const {return population;}
    void setPopulation(int p) {population=p;}

    void show() const;
};

#endif
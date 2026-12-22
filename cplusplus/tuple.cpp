#include <iostream>
#include <tuple>
#include <string>
//接收多返回值不仅可以用结构体，也可以用tuple

std::tuple<std::string,int> createPerson()
{
    return std::make_tuple("zhangsan",18);
}

int main()
{
    //获取tuple中的值 方法1
    std::tuple<std::string,int> person = createPerson();
    std::cout << std::get<0>(person) << std::endl;
    std::cout << std::get<1>(person) << std::endl;

    //获取tuple中的值 方法2
    std::string name;
    int age;
    std::tie(name,age) = createPerson();
    std::cout << name << std::endl;
    std::cout << age << std::endl;

    //获取tuple中的值 方法3  c++17版本以上 方便许多，同样适用于pair  又名结构化绑定
    auto [name1,age1] = createPerson();
    std::cout << name1 << std::endl;
    std::cout << age1<< std::endl;

    auto [a, b] = std::make_pair(1, 2);
    std::cout << a << std::endl;
    std::cout << b << std::endl;

    return 0;
}
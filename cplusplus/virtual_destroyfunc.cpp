#include <iostream>
/*当你写一个扩展的类或子类时，一旦确定此类会有子类，一定要声明其析构函数为虚析构函数*/
class Base
{
public:
    Base() { std::cout << "Base::Base()" << std::endl; }
    /*virtual*/ ~Base() { std::cout << "Base::~Base()" << std::endl; }
};
class Derived : public Base
{
public:
    Derived() { std::cout << "Derived::Derived()" << std::endl; }
    ~Derived() { std::cout << "Derived::~Derived()" << std::endl; }
};

int main()
{
    Base*b=new Base;
    delete b;
    std::cout<<"-----------------------------"<<std::endl;
    Derived *p = new Derived;//1.如果用的就是子类的指针接收，delete销毁时先调用子类的析构函数，再调用父类的析构函数 2.如果用的是父类的指针接收子类，delete此指针销毁时只会调用父类的析构函数，实际子类的析构函数不会调用，因此要在父类的析构函数面前加上virtual，变为虚析构函数
    delete p;
    std::cout<<"-----------------------------"<<std::endl;

    Base*b1=new Derived;
    delete b1;
    std::cout<<"-----------------------------"<<std::endl;
    /*
    Base::Base()
    Base::~Base()
    -----------------------------
    Base::Base()
    Derived::Derived()
    Derived::~Derived()
    Base::~Base()
    -----------------------------
    Base::Base()   //有virtual,即是虚析构函数    
    Derived::Derived()
    Derived::~Derived()
    Base::~Base()
    -----------------------------*/
    /*Base::Base() //无virtual，即非虚析构函数，子类析构函数没用调用，会造成内存泄露
    Derived::Derived()
    Base::~Base()*/

    return 0;
}
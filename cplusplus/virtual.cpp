#include <iostream>
/*virtual 用于修饰函数，使其成为虚函数，虚函数可以被继承，
并且子类可以重写父类的虚函数。重写后便可以利用父类指针调用子类重写的虚函数。*/
/*纯虚函数，在类声明中，没有定义函数体，只声明了函数名，子类继承带有纯虚函数的类，
必须实现纯虚函数，否则会报错。
virtual void print() = 0;就是纯虚函数。
*/
class entity
{
    int x, y;

public:
    virtual void print() = 0;
    void print2()
    {
        std::cout << "entity\n";
    }
};
class player : public entity
{
    char name[50];

public:
    void print()
    {
        std::cout << "player\n";
    }
};
int main()
{
    // entity *e = new entity();
    // e->print();
    entity *p = new player();
    p->print();

    return 0;
}
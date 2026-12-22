#include <iostream>
class Entity{
    public:
    virtual ~Entity(){

    }
};
class Player : public Entity{

};
class Enemy : public Entity{

};
int main()
{
    Entity* player = new Player(); //隐式类型转换
    Entity* enemy = new Enemy(); //隐式类型转换
    Player* p1 = dynamic_cast<Player*>(player);//动态类型转换,前提是Entity有虚析构函数
    Enemy* e1 = dynamic_cast<Enemy*>(enemy);
    //上方是正确的类型转换

    //下方是错误的动态类型转换
    Player* p2 = dynamic_cast<Player*>(enemy);
    Enemy* e2 = dynamic_cast<Enemy*>(player);
    std::cout << (p1==nullptr) << std::endl;
    std::cout << (e1==nullptr) << std::endl;
    std::cout << (p2==nullptr) << std::endl;
    std::cout << (e2==nullptr) << std::endl;
    /*0
    0
    1
    1*/

    Enemy *e3 = static_cast<Enemy*>(player);
    std::cout << (e3==nullptr) << std::endl;//0
    Player *p3 = static_cast<Player*>(enemy);
    std::cout << (p3==nullptr) << std::endl;//0

    Enemy *e4 = (Enemy*)player;
    std::cout << (e4==nullptr) << std::endl; //0
    Player *p4 = (Player*)enemy;
    std::cout << (p4==nullptr) << std::endl;//0
    /*
    类型转换的区别
    在这段代码中，使用了两种类型转换方式：static_cast 和 C 风格的强制类型转换（即 (Type*)）。它们的主要区别如下：

    安全性：

    static_cast：相对安全。它只能进行相关的类型转换，如基类和派生类之间的转换、指针和引用之间的转换等。如果转换不合理，编译器会报错。
    C 风格的强制类型转换：不安全。它可以进行任意类型的转换，即使转换不合理也不会有编译时警告或错误，容易引发运行时错误。
    适用场景：

    static_cast：适用于已知类型关系的转换，如将派生类指针转换为基类指针，或者将基类指针转换为派生类指针（前提是确实是指向派生类的对象）。
    C 风格的强制类型转换：适用于需要绕过类型系统的特殊情况，但应尽量避免使用，因为它可能导致未定义行为。
    可读性和维护性：

    static_cast：更清晰地表达了程序员的意图，便于代码审查和维护。
    C 风格的强制类型转换：语义不明确，难以理解转换的目的，增加了代码维护的难度。
    示例解释
    */
    /*
        建议在现代 C++ 中优先使用 static_cast，因为它提供了更好的类型安全性和可读性，而 C 风格的强制类型转换应尽量避免使用，除非在非常特殊的情况下确实需要绕过类型系统。*/


    //区别
    Entity *entity = new Entity();

    // 使用 static_cast 进行错误的类型转换
    Player *player = static_cast<Player *>(entity); // 会发生编译错误

    // 使用 C 风格的强制类型转换进行错误的类型转换，不会报错，但会引发未定义行为
    Player *player_c_style = (Player *)entity;
    return 0;
}
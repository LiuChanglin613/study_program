#include <iostream>

//1.->最常用的是代替(*指针).访问成员或变量

//2.还可以给自己写的智能指针重载
class Entity{
    private:
        int x;

    public:
    void Print(){
        std::cout << "Print" << std::endl;
    }
};  //上述类如果是在栈上创建，会自动销毁，如果在堆上创建呢？为了自动销毁使用智能指针
class SmartPtr{
    private:
        Entity *m_obj;
    public:
        SmartPtr(Entity *p):m_obj(p){}
        ~SmartPtr(){
            delete m_obj;
        }
        Entity *operator->(){
            return m_obj;
        }
};
/*int main(){
    SmartPtr ptr = new Entity();
    ptr->Print(); //很奇妙！本应该是->->Print()的，会递归到Entity类中
}*/

//3.计算偏移量
struct vector2{
    float y,x,z;
};
int main(){
    long long offset=(long long)&((vector2*)nullptr)->y;
    std::cout << offset << std::endl;//验证了vector2中float x,y,z和float y,x,z在内存中分布是不同的
}
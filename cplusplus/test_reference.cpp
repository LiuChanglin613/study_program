#include <iostream>
/*在 C++ 中，输入参数如果没有加引用（即使用值传递），确实会触发复制构造函数，因为参数会被复制一份。但是，对于返回值，现代 C++ 编译器通常会进行 返回值优化（Return Value Optimization, RVO） 或 命名返回值优化（Named Return Value Optimization, NRVO），从而避免不必要的复制操作。*/
struct Vector{
    float x,y;
    Vector(float x, float y):x(x),y(y)
    {
        std::cout << "Constructor called x="<<x<<"y="<<y<< std::endl;
    }
    Vector(const Vector&v):x(v.x),y(v.y){
        std::cout << "Copy constructor called" << std::endl;
    }
    ~Vector(){
        std::cout << "Destructor called x=" << x << "y=" << y << std::endl;
    }
};
Vector add(Vector&v1, Vector&v2)//输入参数没加引用会复制，但返回值不会，有返回值优化
{
    std::cout << "Add function called" << std::endl;
    Vector v3(v1.x+v2.x, v1.y+v2.y);
    return v3;
}
int main()
{
    // Vector v1(1,2);
    // Vector v2(3,4);
    Vector v1={1,2};
    Vector v2={3,4};
    Vector v3 = add(v1,v2);
    std::cout << v3.x << " " << v3.y << std::endl;
    return 0;
}
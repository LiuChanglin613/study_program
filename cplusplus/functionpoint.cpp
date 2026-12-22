#include <iostream>
/*函数指针格式:
    返回值类型(*函数指针名)(参数列表)
*/
void Print(int x)
{
    std::cout << x << std::endl;
}
int add(int x,int y)
{
    return x+y;
}
void Print2(int x,int (*f)(int ,int ))
{
    std::cout << f(3,4)+x<< std::endl;
}

int main()
{
    typedef void(*F)(int);
    F f= Print;
    f(10);
    typedef int(*G)(int,int);
    //auto g= add;
    G g= add;
    g(10,20);
    int (*h)(int,int)= add;
    std::cout<<h(10,20)<< std::endl;
    Print2(10,add);
    /*lambda表达式也可用在函数指针*/
    Print2(10,[](int x,int y){return x+y;});
    
    return 0;
}
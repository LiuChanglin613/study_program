#include <iostream>
#include <functional>
using namespace std;

/*因此以后可以用function<返回值类型(参数列表)>来定义函数指针，或者用auto来定义函数对象

    即function<返回值类型(参数列表)> 指针名 = [参数列表](参数列表)

    普通的函数指针类型，只能指向没有捕获的普通函数或 lambda 表达式。
    而function兼容
*/
int main()
{
    auto x=[](int a,int b){return a+b;};
    cout<<x(1,2)<<endl;
    int a = 5;
    auto y=[a](int b){return a+b;};
    cout<<y(3)<<endl;
    auto yy = [&]()
    { a = 6; };
    yy();
    auto z = [=](int b)
    { return a + b; };
    cout << z(3) << endl;
    int (*f)(int, int) = [](int x, int y)
    { return x + y; };
    /*一旦lamada表达式中有[=]或[&]或[变量名],类型就不是普通的函数指针类型了]*/
    int (*p)(int,int) = x;//可以，因为x的表达式中[]为空
    //int (*q)(int,int) = y;//不可以，因为y的表达式中[]有捕获)
    function<int(int,int)> g = x;
    function<int(int)> h = z;

    return 0;
}
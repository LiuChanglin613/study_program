#include <iostream>
/*类型双关（Type Punning）是指在程序中，同一个内存区域被用来存储不同数据类型的值。这种技术通常通过指针转换或联合体（union）实现。*/
using namespace std;
struct Entity
{
	int x, y;
};
/*c++的指针是非常灵活的，可以灵活的对内存进行操作*/
int main()
{
    int a = 5;
    double b = a;//这里的隐式转换，会改变原内存的值
    double b1 = *(double *)&a;//这里是类型双关，将int类型的a的值，转换成double类型，但是不会改变原内存的值，就是把a当作double来操作

    /*以下这种直接操作内存*/
    Entity e = { 5, 6 };
    int *p = (int *)&e;
    int y = *(int *)((char *)&e + 4);
    cout << *p << endl;
    cout << y << endl;
    return 0;
}
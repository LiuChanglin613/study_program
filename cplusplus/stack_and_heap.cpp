#include <iostream>
/*
    栈上分配要比堆分配快的多，几乎一条指令就可执行
    堆上分配需要多条指令，涉及到取查询空闲表，记录等多种操作
    因此尽量在栈上分配，如果占用内存过大，或者需要生存周期更长那就到堆上分配
*/
struct vector
{
    /* data */
    float x, y, z;
    vector(float x, float y, float z)
    {
        this->x = x;
        this->y = y;
        this->z = z;
    }
};

int main()
{
    /*下方是栈上分配的*/
    int a = 10;
    int arr[5];
    vector v(1, 2, 3);
    /*堆上分配*/
    int *p = new int;
    *p = 10;
    int *p1=new int[5];
    vector*p2=new vector(1,2,3);
    delete p;
    delete[] p1;
    delete p2;
    return 0;
}

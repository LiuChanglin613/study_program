#include <iostream>
using namespace std;

int main()
{
    /*二维数组：本质上第一维是指向数组的指针，第二维是才是数据*/
    int **a2d=new int*[5];
    for(int i=0;i<5;i++)
    {
        a2d[i]=new int[5];
    }
    int* p=a2d[0];
    int a= a2d[0][1];
    //第一维是指针，第二维是数据

    /*释放空间和创建是相反的*/
    for(int i=0;i<5;i++)
    {
        delete [] a2d[i];
    }
    delete [] a2d;

    /*三维数组*/
    int ***a3d=new int**[5];
    for(int i=0;i<5;i++)
    {
        a3d[i]=new int*[5];
        for(int j=0;j<5;j++)
        {
            int **ptr=a3d[i];
            ptr[j]=new int[5];
            /*a3d[i][j]=new int[5];*/
        }
    }
    /*以上方式都会造成内存碎片问题，因为会随机分配到不同的地址，应该用一维代替多维，提高cache命中率*/
    int *a3d_1d=new int[5*5*5];
    int *p3d=a3d_1d;
    for(int i=0;i<5;i++)
    {
        for(int j=0;j<5;j++)
        {
            for(int k=0;k<5;k++)
            {
                p3d[i * 5 * 5 + j * 5 + k] = i * 5 * 5 + j * 5 + k;
            }
        }
    }
    /*以上这种方式效率更快，不仅仅是因为就调用一次new,这种方式创建的内存是连续的，利于cpu缓存*/

    /*以下这种方式创建的二维数组也是连续的，当你使用 new int[10][10] 时，编译器会在堆上分配一块连续的内存区域，用于存放100个整数（10行10列）。这块内存是连续的，就像你在栈上声明 int a[10][10]; 一样。*/
    // 创建一个10x10的二维数组
    int(*x)[10] = new int[10][10]; // new int[10][10] 返回的实际上是一个指向第一个元素的指针，这个指针可以被看作是指向一个包含10个int的数组的指针。

    // 初始化数组
    for (int i = 0; i < 10; ++i)
    {
        for (int j = 0; j < 10; ++j)
        {
            x[i][j] = i * 10 + j;
        }
    }

    // 打印数组
    for (int i = 0; i < 10; ++i)
    {
        for (int j = 0; j < 10; ++j)
        {
            std::cout << x[i][j] << " ";
        }
        std::cout << std::endl;
    }

    // 释放内存
    delete[] x;
}
#include <iostream>

/*---------示例2----------*/
struct vector2
{
    float x, y;
};
struct vector4
{
    // float x, y, z,w;
    // vector2& getA()
    // {
    //     return *(vector2*)&x;//1：类型双关
    // }
    union 
    {
       struct{
        float x, y,z,w;
       };
       struct{
           vector2 a, b;  //a和x,y的内存是一样的，b和z,w的内存是一样的
       };
    };
    
};
void Printvector(vector2& v2)
{
    std::cout << v2.x << " " << v2.y << std::endl;
}

int main()
{
    /*-------示例1---------*/
    struct Union{
        union{
            float a;
            int b;
        };
    };
    Union u;
    u.a = 2.0f;
    std::cout << u.a << " " << u.b << std::endl; // 2 1073741824 //这里打印b会把原本a存储的浮点数据当作int打印，它们共用一片内存


    /*---------示例2----------*/
    vector4 v4 = {1.0f, 2.0f, 3.0f, 4.0f};
    Printvector(v4.a);
    Printvector(v4.b);
    v4.z = 500.0f;
    std::cout << "---------------------------"<< std::endl;
    Printvector(v4.a);
    Printvector(v4.b);
    /*out:
    1 2
    3 4
    ---------------------------
    1 2
    500 4
    */

    return 0;
}
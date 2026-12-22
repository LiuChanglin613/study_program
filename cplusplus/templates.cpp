#include <iostream>
/*模板就类似于宏进行替代*/
/*问题*/
/*要写多个函数重载
void Print(int value){
    std::cout << value << std::endl;
}
void Print(double value){
    std::cout << value << std::endl;
}*/
template <typename T>
void Print(T value){
    std::cout << value << std::endl;
} // 如果模板函数没有被调用，编译器通常不会对其进行实例化，也就不会检查其中的语法错误。(少部分编译器)，但我目前用的mingw就会检查

// template <typename T, int N> 甚至如下
template <typename T, T N>
class Array
{
    T arr[N];
    public:
    int getSize(){
        return N;
    }
};
int main()
{
    // Print<int>(5);
    // Print<float>(5.2);
    Array<int, 5> a;
    Array<bool, 5> b;
    std::cout << a.getSize() << std::endl;
    return 0;
}
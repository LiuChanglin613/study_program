#include<iostream>
#include <array>
#include <algorithm>
/*
std::array 数组与普通数组的区别
类型安全：

普通数组：普通数组（如 int arr1[5]）是一个原始的C风格数组，其类型信息仅限于元素类型和数组大小。
std::array：std::array 是一个模板类，具有更丰富的类型信息。它不仅包含元素类型和数组大小，还提供了更多的成员函数和操作。
边界检查：

普通数组：普通数组没有任何内置的边界检查机制。访问越界元素不会引发运行时错误或异常，而是导致未定义行为（Undefined Behavior, UB）。
std::array：std::array 提供了一个 at 方法，该方法会在访问越界时抛出 std::out_of_range 异常。默认的 [] 操作符不进行边界检查，但 at 方法提供了额外的安全性。
STL兼容性：

普通数组：普通数组不能直接用于STL算法和容器，需要转换为指针或使用范围。
std::array：std::array 是STL的一部分，可以直接用于STL算法和容器。例如，可以使用 std::sort 对 std::array 进行排序。
成员函数：

普通数组：普通数组没有成员函数，只能通过指针操作和数组索引来访问和修改元素。
std::array：std::array 提供了许多成员函数，如 size()、empty()、front()、back()、data() 等，方便进行各种操作。
可传递性和返回值：

普通数组：普通数组在函数参数传递和返回值时会退化为指针，失去数组大小信息。
std::array：std::array 可以作为整体传递和返回，保留了数组大小信息。
初始化：

普通数组：普通数组可以通过花括号初始化，但语法较为简单。
std::array：std::array 也可以通过花括号初始化，并且支持更复杂的初始化方式，如使用 std::initializer_list。
*/
int main()
{
    /*array和普通数组的区别:
    普通数组（如 int arr1[5]）在C++中没有任何内置的边界检查机制。
    std::array 提供了一些额外的安全性和便利性，但它默认情况下也不进行边界检查。访问越界元素同样会导致未定义行为。
        然而，std::array 提供了一个 at 方法，该方法会在访问越界时抛出 std::out_of_range 异常。这是与普通数组的主要区别之一。
    */
    // 普通数组
    int arr1[5] = {1, 2, 3, 4, 5};

    // std::array
    std::array<int, 5> arr = {1, 2, 3, 4, 5};

    // 普通数组越界访问
    arr1[6] = 1;
    std::cout << arr1[6] << std::endl;

    // std::array 越界访问
    try
    {
        arr.at(6) = 1; // 抛出 std::out_of_range 异常
    }
    catch (const std::out_of_range &e)
    {
        std::cerr << "越界访问: " << e.what() << std::endl;
    }

    // 默认的 [] 操作符不检查边界
    arr[6] = 1;
    std::cout << arr[6] << std::endl;

    // STL兼容性
    std::sort(arr.begin(), arr.end());

    // 成员函数
    std::cout << "Size of arr: " << arr.size() << std::endl;
    std::cout << "First element of arr: " << arr.front() << std::endl;
    std::cout << "Last element of arr: " << arr.back() << std::endl;

    return 0;

}


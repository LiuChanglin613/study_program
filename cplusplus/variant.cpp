/*单一变量存放多种类型的数据*/
#include <variant>
#include <iostream>
#include <string>
#include <fstream>

enum class ErrorCode
{
    None = 0,
    NotFound = 1,
    NoAccess = 2
};
// optional只能存放一种类型的数据，不能返回错误信息
std::variant<std::string, ErrorCode> readfile_as_string() // 相较于optional，variant可以存放多种类型的数据，能返回更多错误信息
{
    std::ifstream file("file.txt");
    if (file)
    {
        std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
        return content;
    }
    return ErrorCode::NotFound;
}

int main()
{
    std::variant<std::string, int> data;
    std::cout << sizeof(int) << std::endl;         // 4
    std::cout << sizeof(std::string) << std::endl; // 32
    std::cout << sizeof(data) << std::endl;        // 40
    //-------------------------
    data = "hello world";
    std::cout << std::get<std::string>(data) << std::endl; // 获取值
    std::cout << data.index() << std::endl;                // 0 string的的index为0，int的index为1
    if (auto value = std::get_if<std::string>(&data))      // 如果类型匹配，则返回指针，否则返回null
    {
        std::cout << *value << std::endl;
    }
    else
    {
        // 处理另外一种类型
    }
    // std::any可以存储任意类型，甚至不用像variant一样列出所有类型，但缺点是超过一定字节数会进行堆空间分配，造成性能缺失，一般不用
}

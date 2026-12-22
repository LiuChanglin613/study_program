#include <iostream>
#include <string_view>
#include <string>

static int call_count = 0;
void* operator new (size_t size)
{
    call_count++;
	std::cout << "allocate:"<<size<<"bytes" << std::endl;
	return malloc(size);
}

void printName(const std::string name)
{
    std::cout << name << std::endl;
}
int main()
{
    //std::string s = "hello world"; 当string类型超过了一定长度时，在堆上申请内存，会调用new
    std::string s(100, 'a');//会调用1次new
    std::string first=s.substr(0, 5);
    std::string last=s.substr(6, 5);
    printName(first);
    printName(last);
    std::cout << "call_count:" << call_count << std::endl;
    
}

/* 调试模式下
#include <iostream>
#include <string_view>
#include <string>

static int call_count = 0;
void* operator new (size_t size)
{
    call_count++;
    std::cout << "allocate:" << size << "bytes" << std::endl;
    return malloc(size);
}

void printName(const std::string_view name)
{
    std::cout << name << std::endl;
}
int main()
{
    /*
    std::string s = "hello world";
    //std::string s(100, 'a');//会调用1次new
    std::string first = s.substr(0, 5);
    std::string last = s.substr(6, 5);
    printName(first);
    printName(last);
    std::cout << "call_count:" << call_count << std::endl;*/
/*
    allocate:8bytes
    allocate:8bytes
    allocate:8bytes
    hello
    world
    call_count:3
*/

//-------------------------优化如下-----------------
/*
std::string s = "hello world"; //就这里会调用一次new


std::string_view f(s.c_str(), 3);//c++17引入的、
std::string_view l(s.c_str() + 4, 5);
printName(f);
printName(l);
std::cout << call_count << std::endl;//1
*/
/*
//-------------------------优化如下最后如下-----------------

// 可以优化为：
const char *s = "hello world";

std::string_view f(s, 3); // c++17引入的、
std::string_view l(s + 4, 5);
printName(f);
printName(l);
std::cout << call_count << std::endl; // 0
}

*/
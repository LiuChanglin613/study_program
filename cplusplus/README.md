# C++ 学习笔记与练习

这里有 27 个独立的 C++ 练习。每个 `.cpp` 都有自己的 `main()`，注释里保留了不同写法、输出结果和踩过的坑。复习时可以先读笔记，再打开对应源码，试着预测输出。

**[在线阅读速查笔记](./C++学习速查笔记.md)**　[下载 Word 版](./C++学习速查笔记.docx)

## 从一个问题开始

| 主题 | 可以用代码验证的问题 | 对应练习 |
| --- | --- | --- |
| [传参、拷贝与资源释放](./C++学习速查笔记.md#objects) | 把 `PrintString` 改成常量引用后，为什么只剩一次拷贝？ | [引用与返回值](./test_reference.cpp)、[深浅拷贝](./copy_and_copyconstructor.cpp)、[栈与堆](./stack_and_heap.cpp)、[作用域](./objectscope.cpp)、[智能指针](./smartpoint.cpp) |
| [数组、容器与排序](./C++学习速查笔记.md#containers) | 空容器调用 `reserve(3)` 后，能直接写 `v[0]` 吗？ | [array](./std_array.cpp)、[vector](./std_vector.cpp)、[多维数组](./duowei_array.cpp)、[自定义排序](./std_sort.cpp) |
| [多态与类型转换](./C++学习速查笔记.md#polymorphism) | 用基类指针销毁派生对象时，两个析构函数按什么顺序执行？ | [虚函数](./virtual.cpp)、[虚析构](./virtual_destroyfunc.cpp)、[类型转换](./cast.cpp)、[箭头运算符](./the_arrow.cpp)、[类型双关](./leixingshuangguan.cpp)、[联合体](./union.cpp) |
| [函数、Lambda 与模板](./C++学习速查笔记.md#callbacks) | 同一个变量从 5 变成 6 后，为什么两个 Lambda 分别算出 8 和 9？ | [函数指针](./functionpoint.cpp)、[Lambda](./lamada.cpp)、[模板](./templates.cpp)、[命名空间](./namespace.cpp)、[static](./static.cpp) |
| [字符串与返回值](./C++学习速查笔记.md#values) | 怎么区分“打开失败”和“成功读到空文件”？ | [string_view](./string_view.cpp)、[tuple](./tuple.cpp)、[optional](./optional.cpp)、[variant](./variant.cpp) |
| [线程、计时与综合练习](./C++学习速查笔记.md#practice) | 怎么让工作线程退出？计时器有没有算上对象销毁？ | [线程](./thread.cpp)、[计时器](./time.cpp)、[分类管理系统](./homework.cpp) |

## 运行一个练习

推荐使用 C++17。以下命令在仓库根目录的 PowerShell 中执行，需要先安装支持 C++17 的 G++。

```powershell
g++ -std=c++17 -Wall -Wextra .\cplusplus\std_sort.cpp -o "$env:TEMP\study_sort.exe"
& "$env:TEMP\study_sort.exe"
```

预期输出为 `2 3 5 9 1`。比较器把所有的 `1` 放到末尾，其余数字按升序排列。可以再加一个 `1`，检查两个相同元素比较时是否返回 `false`。

换题时只需替换命令中的源文件。目录里的 `exe/`、`output/` 和 `time.exe` 是以前的编译结果，可能与当前源码不同，建议从源码重新编译。

## 值得回看的几个坑

- **编译报错**　[cast.cpp](./cast.cpp#L69) 重复声明了 `player`。即使改名，错误的向下转型仍会触发未定义行为。
- **输出不可靠**　[std_array.cpp](./std_array.cpp) 包含越界访问，[virtual_destroyfunc.cpp](./virtual_destroyfunc.cpp) 通过没有虚析构函数的基类删除派生对象。两例都不能用某一次输出推断语言规则。
- **线程同步**　[thread.cpp](./thread.cpp) 中两个线程读写同一个普通 `bool`。笔记第 6 节给出了原子变量写法。本机 MinGW 8.1.0 的 win32 版本缺少该例需要的线程支持，可用 Visual Studio 2022 编译。

## 综合练习与参考图

[分类管理系统](./homework.cpp) 用 `vector<Catalog>` 保存分类。先添加父编号为 `-1` 的“编程”，再逐级添加“C++”和“容器”。选择菜单 3 查看树形结构，试着删除“C++”，观察有子分类时程序如何处理。菜单 7 会把当前记录写入工作目录下的 `catalog3.dat`，再次保存会覆盖该文件。

理解编译和库文件时，可以按顺序看这三张图。

1. [源码与二进制文件](./源码与二进制文件.png)
2. [二进制库的目录解析](./二进制库的目录解析.png)
3. [动静态库文件解析](./动静态库文件解析.png)

# C++ 学习速查笔记

按 C++17 整理。示例沿用练习里的类型和函数名，省略部分头文件与 `main`。

[1 对象与拷贝](#objects)　[2 容器与排序](#containers)　[3 多态与转换](#polymorphism)　[4 函数与模板](#callbacks)　[5 字符串与返回值](#values)　[6 线程与实战](#practice)

<a id="objects"></a>

## 1 传参、拷贝与资源释放

### 值传递和引用传递怎么选？

| 形参 | 函数拿到什么 | 适用场景 |
| --- | --- | --- |
| `T x` | 独立的值，传变量时通常会拷贝 | 小对象，或需要保留一份副本 |
| `const T& x` | 原对象的只读引用 | 只读大对象，如打印字符串 |
| `T& x` | 原对象的可写引用 | 希望调用者看到修改 |

```cpp
Vector add(const Vector& a, const Vector& b) {
    return Vector{a.x + b.x, a.y + b.y};
}
```

`add({1, 2}, {3, 4})` 得到 `(4, 6)`。C++17 直接构造上面的返回值。原例的 `return v3;` 也可能省去拷贝（NRVO），但不保证。别返回局部变量的引用。

### 为什么改了 s2，s1 还是 hello？

```cpp
String s1 = "hello";
String s2 = s1;     // 拷贝构造，另分配一份字符数组
s2[1] = 'a';        // s2 变为 hallo，s1 仍是 hello
```

**如果 s2 已存在，** `s2 = s1;` 会调用拷贝赋值。原例的默认赋值只浅拷贝指针，导致旧缓冲区泄漏和重复释放。可用 `std::string` 管理字符。

把 `PrintString(String s)` 改为 `PrintString(const String& s)`，原例的拷贝次数从 3 降到 1。

### 谁负责释放对象？

**RAII** 用析构函数释放资源。普通局部对象（常在栈上）出作用域就析构。裸指针出作用域，`new` 创建的堆对象仍在。手动管理时，`new` 配 `delete`，`new[]` 配 `delete[]`。

| 需求 | 选择 | 关键操作 |
| --- | --- | --- |
| 一个所有者 | `std::unique_ptr` | `make_unique` 创建，用 `std::move` 转交 |
| 多方共同持有 | `std::shared_ptr` | 最后一个所有者释放时销毁对象 |
| 只观察，不延长寿命 | `std::weak_ptr` | `if (auto p = w.lock())` 成功后再用 `p` |

**作用域。** 外层共享指针 `e0` 让对象继续存活。若只剩弱引用，`lock()` 返回空指针。

**对应源码**　[test_reference.cpp](./test_reference.cpp)　[copy_and_copyconstructor.cpp](./copy_and_copyconstructor.cpp)　[stack_and_heap.cpp](./stack_and_heap.cpp)　[objectscope.cpp](./objectscope.cpp)　[smartpoint.cpp](./smartpoint.cpp)

<a id="containers"></a>

## 2 数组、vector 与排序

### 先确定长度是否会变

固定长度可用 `std::array<int, 5>`，需要追加或删除时用 `std::vector<int>`。两者都支持 `.size()` 和 `.at(i)`。内置数组也能用 `std::sort(std::begin(a), std::end(a))` 排序。

**长度为 5，合法下标是 0 到 4。** `at(6)` 抛出 `std::out_of_range`。`arr[6]` 越界属于未定义行为（UB），程序可能崩溃，也可能看似正常。别用输出结果判断访问是否合法。

### reserve 和 resize 到底改了什么？

`size()` 看已有元素数，`capacity()` 看容量。从 `std::vector<int> v;` 开始，依次执行下表。

| 操作 | size() | 此时的内容 | 能否写 v[0]？ |
| --- | ---: | --- | --- |
| `v.reserve(3);` | 0 | 空，容量至少为 3 | 不能 |
| `v.push_back(7);` | 1 | `[7]` | 能 |
| `v.resize(3);` | 3 | `[7, 0, 0]` | 能 |
| `v.resize(1);` | 1 | `[7]`，容量不变 | 能 |

**减少拷贝。** 在 `vector<vertx>` 练习中，先 `reserve(3)` 避免前三次追加时扩容，再用 `emplace_back(1, 2, 3)` 直接构造新元素。已有对象可用 `push_back`。一旦重新分配存储，指向旧元素的指针、引用和迭代器都会失效。

### 二维数组一定是 int** 吗？

`int a[5][5]{}` 是连续的五行，每行五个整数。`int**` 逐行 `new[]` 时，各行不保证相邻，要先释放每行再释放指针数组。行列数运行时才知道，可用一维 `vector`。

```cpp
std::vector<int> grid(5 * 5);
grid[2 * 5 + 3] = 8;    // 下标从 0 开始，位置 = 行号 × 列数 + 列号
```

### 怎样升序排列，再把所有的 1 放到末尾？

```cpp
std::vector<int> v{5, 9, 2, 3, 1};
std::sort(v.begin(), v.end(), [](int a, int b) {
    if (a == 1) return false;
    if (b == 1) return true;
    return a < b;
});    // 2 3 5 9 1
```

比较器返回 `true` 表示 `a` 应排在 `b` 前面。拿两个 `1` 测试，第一条分支返回 `false`，满足“自己不能排在自己前面”的要求。普通升序也要用 `<`，别写 `<=`。

**对应源码**　[std_array.cpp](./std_array.cpp)　[std_vector.cpp](./std_vector.cpp)　[duowei_array.cpp](./duowei_array.cpp)　[std_sort.cpp](./std_sort.cpp)

<a id="polymorphism"></a>

## 3 虚函数、类型转换与内存布局

### 用基类指针调用，执行哪个版本？

```cpp
struct Entity {
    virtual void print() const = 0;
    virtual ~Entity() = default;
};
struct Player : Entity {
    void print() const override { std::cout << "player"; }
};
std::unique_ptr<Entity> owner = std::make_unique<Player>();
owner->print();    // player
```

**虚函数看实际对象。** `= 0` 声明纯虚函数，`Entity` 是抽象类。派生类若仍有未实现的纯虚函数，也不能实例化。`override` 让编译器检查签名，漏写 `const` 就会报错。

**通过基类指针删除派生对象时，基类要有虚析构函数。** 上例先析构 `Player`，再析构 `Entity`。若基类析构非虚，`Base* b1 = new Derived; delete b1;` 会触发未定义行为。

### 向下转型后，非空就代表成功吗？

| 写法 | 什么时候用 | 遇到类型不符时 |
| --- | --- | --- |
| `dynamic_cast<Player*>(p)` | 从多态基类指针向下转型 | 指针版返回 `nullptr` |
| `static_cast<Player*>(p)` | 已确定实际类型为 `Player` | 错误下转会触发 UB |
| `(Player*)p` | 读旧代码时常见 | 不做运行时检查 |

表中 `p` 是 `Entity*`。基类有虚函数即可进行这种动态检查。`dynamic_cast` 的引用版失败会抛出 `std::bad_cast`。

**回看 cast.cpp。** 前四次判空分别是 `0 0 1 1`。第 69 行因重复声明 `player` 报错。即使换个变量名，强行把实际的 `Entity` 对象当作 `Player` 仍然不安全。

### 取成员、转数值、读字节要分开

**访问成员。** 对普通指针，`p->x` 等价于 `(*p).x`。智能指针可重载 `operator->`。查询标准布局类型的成员偏移用 `offsetof(vector2, y)`（`<cstddef>`），别借空指针取成员地址。

**转换数值。** `int a = 5; double b = a;` 得到 `5.0`，`a` 仍是 `5`。用 `*(double*)&a` 强读会违反类型访问规则，还可能读越界。取结构体成员直接写 `e.y`，别猜偏移量是 4。

**查看位模式。** `union` 共享存储，写 `float` 后读 `int` 成员属于未定义行为。要查看 `float f` 的字节，声明 `unsigned char bytes[sizeof f];` 后用 `std::memcpy(bytes, &f, sizeof f);` 复制。

**对应源码**　[virtual.cpp](./virtual.cpp)　[virtual_destroyfunc.cpp](./virtual_destroyfunc.cpp)　[cast.cpp](./cast.cpp)　[the_arrow.cpp](./the_arrow.cpp)　[leixingshuangguan.cpp](./leixingshuangguan.cpp)　[union.cpp](./union.cpp)

<a id="callbacks"></a>

## 4 函数指针、Lambda 与模板

### 给 Print2 传入一段计算逻辑

```cpp
using Op = int (*)(int, int);
void Print2(int x, Op f) { std::cout << f(3, 4) + x; }
void demo() { Print2(10, [](int a, int b) { return a + b; }); }    // 17
```

从 `(*)(int, int)` 看出，`Op` 是函数指针，指向接收两个 `int` 并返回 `int` 的函数。原例传 `add` 和传上面的无捕获 Lambda，都先算 `3 + 4`，再加 `10`。

### 捕获的是旧值，还是变量本身？

```cpp
int a = 5;
auto y = [a](int b) { return a + b; };
auto change = [&a] { a = 6; };
change();
auto z = [=](int b) { return a + b; };
```

| 捕获方式 | 保存的内容 | 回看练习 |
| --- | --- | --- |
| `[]` | 不捕获局部变量 | 签名匹配时可转为普通函数指针 |
| `[a]` 或 `[=]` | 指定变量或按需捕获的变量副本 | `y(3)` 得 8，`z(3)` 得 9 |
| `[&a]` 或 `[&]` | 对原变量的引用 | `change()` 改了外层的 `a` |

**存回调。** 局部使用时优先用 `auto`。需要用同一种类型保存不同的可调用对象时，可写 `std::function<int(int)> h = z;`。它不会延长被引用变量的寿命。

### 模板中的元素类型和长度要分开

```cpp
template<class T, std::size_t N>
struct Array { T data[N]; };
Array<bool, 5> flags{};    // 五个 bool，初值都是 false
```

原写法 `template<typename T, T N>` 让长度也变成了 `T`。当 `T` 为 `bool` 时，就无法表示长度 5。模板有类型检查，普通语法错误可能在定义时就报出，依赖 `T` 的错误常在实例化时暴露。

### 同名函数和 static 变量怎么区分？

`namespace a = apple;` 给命名空间起别名。`a::print()` 和 `a::orange::print()` 各调各的。`using namespace apple::orange;` 只引入内层名字，不会同时引入外层的 `print`。

**看 static 写在哪。** 命名空间里表示内部链接，只在本编译单元可见。类静态成员由实例共享。函数内的 `static int i = 0;` 保留旧值，连续三次执行 `++i` 得到 1、2、3。

**对应源码**　[functionpoint.cpp](./functionpoint.cpp)　[lamada.cpp](./lamada.cpp)　[templates.cpp](./templates.cpp)　[namespace.cpp](./namespace.cpp)　[static.cpp](./static.cpp)

<a id="values"></a>

## 5 字符串切片与返回值设计

### 只读一段文字，要不要复制？

```cpp
std::string s = "hello world";
std::string_view text{s};
auto first = text.substr(0, 5);    // hello
auto last  = text.substr(6, 5);    // world
```

**先建视图，再切片。** `s.substr(0, 5)` 创建新字符串，`text.substr(0, 5)` 只生成视图。`string_view` 只记录起点和长度。原字符串销毁或重新分配缓冲区后，旧视图就可能悬空。

**易错写法。** `std::string_view v = s.substr(0, 5);` 中的临时字符串在分号处销毁。想独立保存结果就用 `std::string`。视图末尾也不保证有 `'\0'`，不能把 `data()` 当作以零结尾的字符串使用。

### 函数要返回几项信息？

| 问题 | 返回类型 | 如何取值 |
| --- | --- | --- |
| 姓名和年龄都要 | `std::tuple<std::string, int>` | `auto [name, age] = createPerson();` |
| 内容可能不存在 | `std::optional<std::string>` | 先 `if (r)`，再读 `*r` |
| 内容或错误码 | `std::variant<std::string, ErrorCode>` | `std::get_if<std::string>(&r)` |

`createPerson()` 返回 `"zhangsan"` 和 `18`。结构化绑定会声明新变量。若已有 `name` 和 `age`，可用 `std::tie(name, age) = createPerson();`。字段多且含义固定时，具名结构体更易读。

### 文件为空和打开失败，怎样区分？

`optional.cpp` 里“读文件”还只是注释。下面补上读取步骤。文件流离开作用域后自动关闭。

```cpp
std::optional<std::string> readFile(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return std::nullopt;
    std::string s;
    char ch;
    while (in.get(ch)) s += ch;
    if (in.bad() || !in.eof()) return std::nullopt;
    return s;
}
```

**空文件也算读取成功。** 令 `auto r = readFile(path);`，此时 `r.has_value()` 为真，`r->empty()` 也为真。`r.value_or("读取失败")` 仅在无值时用备用文本，读空文件仍返回空串。

**想知道失败原因。** `variant.cpp` 中，`get_if` 匹配时返回指针，否则返回空指针。原函数把打开失败统一归为 `NotFound`，若要区分权限不足，还需检查实际错误原因。

**对应源码**　[string_view.cpp](./string_view.cpp)　[tuple.cpp](./tuple.cpp)　[optional.cpp](./optional.cpp)　[variant.cpp](./variant.cpp)

<a id="practice"></a>

## 6 线程、计时与分类树实战

### 工作线程如何安全退出？

两个线程未同步就读写同一个 `bool` 会产生数据竞争。可用原子变量作停止标志。

```cpp
std::atomic<bool> stop{false};
std::thread worker([&stop] {
    while (!stop.load())
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
});
std::cin.get();
stop.store(true);
worker.join();
```

**先通知，再等待。** `store(true)` 发出停止请求，`join()` 等线程结束。`sleep_for` 只暂停当前线程。若要共同修改容器，用 `std::mutex` 和 `std::lock_guard` 保护读写。

**本机实测。** `thread.cpp` 在 MinGW 8.1.0（win32）下找不到 `std::thread`，在 Visual Studio 2022 下通过 C++17 语法检查。

### Timer 测到了哪一段？

用 `std::chrono::steady_clock::now()` 记录起止时刻，再把差值换算成毫秒。

```cpp
std::chrono::duration<double, std::milli> ms = end - start;
std::cout << ms.count() << " ms";
```

`time.cpp` 先声明 `ptrs`，后声明 `Timer1 t`，所以 `t` 先析构。计时覆盖创建和赋值循环。想算上数组销毁，把计时器放在数组前。比较性能时，保持优化选项一致，多测几轮。

### 分类树怎样从一张表打印出来？

`vector<Catalog>` 保存编号 `Key`、父编号 `Parent` 和标题 `Caption`。从 `Parent` 为 `"-1"` 的根开始，`PreOrder` 先打印自己，再递归打印子节点，每层缩进 4 个空格。

```text
|-- 编程 (A)
    |-- C++ (B)
        |-- 容器 (C)
```

**改编号要同步更新子节点。** 若把 `B` 改为 `X`，却不更新 C 的 `Parent`，打印时就找不到“容器”。添加时检查编号唯一、父节点存在，改父节点时避免成环，删除前检查是否还有子节点。

**查找与存盘。** 每个节点都要扫描全表，总耗时为 O(n²)。可先按父编号给子节点分组。若把字符数组换成 `std::string`，应按字段保存长度和内容，别再直接写入结构体字节。

**对应源码**　[thread.cpp](./thread.cpp)　[time.cpp](./time.cpp)　[homework.cpp](./homework.cpp)

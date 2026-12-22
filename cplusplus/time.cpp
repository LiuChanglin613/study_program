#include <iostream>
#include <chrono>
#include <thread>
#include <array>

struct Timer{
    std::chrono::time_point<std::chrono::high_resolution_clock> start,end;
    std::chrono::duration<double> elapsed_seconds;
    Timer()
    {
        start = std::chrono::high_resolution_clock::now();     
    }
    ~Timer()
    {
        end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed_seconds = end - start;
        std::cout << "函数耗时: " << elapsed_seconds.count() << "s\n";
    }
};

class Timer1{
    public:
    Timer1()
    {
        start = std::chrono::high_resolution_clock::now();     
    }
    void stop()
    {
        auto end = std::chrono::high_resolution_clock::now();
        auto start=std::chrono::time_point_cast<std::chrono::microseconds>(this->start).time_since_epoch().count();
        auto stop=std::chrono::time_point_cast<std::chrono::microseconds>(end).time_since_epoch().count();
        auto duration=stop-start;
        auto ms=duration*0.001;

        std::cout << "函数耗时: " <<ms << "ms\n";
    }
    ~Timer1()
    {
        stop();
   }
   private:
       std::chrono::time_point<std::chrono::high_resolution_clock> start;
};
void function()
{
    Timer t;
    for (int i = 0;i<10000;i++)
    {
        std::cout << "hello world" << std::endl;
    }
}
struct vector2
{
    float x,y;
    /* data */
};

int main()
{
    using namespace std::literals::chrono_literals;
    auto start = std::chrono::steady_clock::now();
    auto start1=std::chrono::high_resolution_clock::now();
    //std::this_thread::sleep_for(1s);
    auto end = std::chrono::steady_clock::now();
    auto end1=std::chrono::high_resolution_clock::now();
    /*steady_clock：适用于需要稳定时间间隔测量的场景，例如性能测试、计时器等。
    high_resolution_clock：适用于需要高精度时间测量的场景，例如科学计算、实时系统等。*/
    std::chrono::duration<double> elapsed_seconds = end - start;
    std::chrono::duration<double> elapsed_seconds1=end1-start1;
    std::cout << "elapsed time: " << elapsed_seconds.count() << "s\n";
    std::cout << "elapsed time: " << elapsed_seconds1.count() << "s\n";
    //function();

    std::cout << "make_shared_ptr";
    {
        std::array<std::shared_ptr<vector2>, 1000> ptrs;
        Timer1 t;
        for (int i = 0;i<ptrs.size();i++)
        {
            ptrs[i] = std::make_shared<vector2>();
        
        }
    }std::cout << "new_shared_ptr";
    {
        std::array<std::shared_ptr<vector2>, 1000> ptrs;
        Timer1 t;
        for (int i = 0;i<ptrs.size();i++)
        {
            ptrs[i] = std::shared_ptr<vector2>(new vector2);
        
        }
    }
    std::cout << "make_unique_ptr";
    {
        std::array<std::unique_ptr<vector2>, 1000> ptrs;
        Timer1 t;
        for (int i = 0;i<ptrs.size();i++)
        {
            ptrs[i] = std::make_unique<vector2>();
        }
    }
    //注意以上测试方法要关注release模式下代码的优化，实际运行的代码可能与我们写的不一样，编译器会进行优化



    return 0;
}
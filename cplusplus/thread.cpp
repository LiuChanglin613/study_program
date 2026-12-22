#include <iostream>
#include <thread>
/*mingw引入此文件会报错，在vs中就不会了*/
bool s_over = false;
void dowork()
{
    using namespace std::literals::chrono_literals;

    std::cout << "started thread id =" << std::this_thread::get_id() << std::endl; // 24984
    while (!s_over)
    {
        std::cout << "Hello from a worker thread!\n";
        // 如果没用上面的using namespace :std::this_thread::sleep_for(std::chrono::seconds(1));
        std::this_thread::sleep_for(1s);
    }
}

int main()
{
    std::thread worker(dowork);
    std::cin.get();
    s_over = true;
    std::cout << "finished" << std::endl;
    std::cout << "started thread id =" << std::this_thread::get_id() << std::endl; // 24668
    worker.join();
    std::cin.get();

    return 0;
}
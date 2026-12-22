#include <iostream>
#include <algorithm>
#include <vector>
int main()
{
    std::vector<int> v{ 5, 9, 2, 3, 1 };
    std::sort(v.begin(), v.end(),[](int a, int b){
        /*返回true,则a在前*/
        if(a==1) return false;
        if(b==1) return true;
        /*上面代表升序排序，但1相反，要放后面*/
        return a < b;
    });
    for(auto i:v)
    {
        std::cout << i << " ";
    }
    
    return 0;
}
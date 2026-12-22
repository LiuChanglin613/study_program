#include <iostream>
/*命名空间是为了解决函数重名问题，c语言没用命名空间，因此像很多库它们的函数名都是以库名开头的
比如，glutinit()就是glut库下的函数
*/
namespace apple{namespace orange{
        void print(){
            std::cout<<"apple orange"<<std::endl;
        }
    }
    void print(){
        std::cout<<"apple"<<std::endl;
    }

}

int main()
{
    namespace a=apple;
    a::print();
    a::orange::print();
    
    using namespace apple ::orange; /*等价于using namespace apple;using namespace orange;但用这两命令就会使print有歧义了，不知道是用apple下的还是apple::orange下的print了*/
    print();
    a::orange::print();

    return 0;
}




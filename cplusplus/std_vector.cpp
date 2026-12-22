#include <iostream>
#include <vector>
/*动态数组本质上是先创建一片空间，满了就把它们复制到新的空间，再释放旧的空间*/

struct vertx{
    int x, y, z;
    vertx(){
        std::cout << "default constructed" << std::endl;
    }
    vertx(int a, int b, int c):x(a), y(b), z(c){
        std::cout << "constructed" << std::endl;
    }
    vertx(const vertx &v):x(v.x), y(v.y), z(v.z){
        std::cout << "copy constructed" << std::endl;
    }
};
int main()
{
    //特别注意：容器存对象是尽量用对象，不要存对象指针，因为存对象效率更高，但如果对象很大，比如大型字符串时，因为扩容会复制，而指针只是数字，存指针又更好，因此根据情况自己判断，但最好还是能存对象就存对象，别存对象指针。
    std::vector<vertx> v;
    /*v.push_back(vertx(1,2,3));
    v.push_back(vertx(4,5,6));
    v.push_back(vertx(7,8,9));*/
    //与上方等价
    /*
    v.push_back({1, 2, 3});
    v.push_back({4, 5, 6});
    v.push_back({7, 8, 9});*/
    /*运行结果:
    constructed  -------v.push_back(vertx(1,2,3));先在栈帧中创建对象，调用构造
    copy constructed ----  v.push_back(vertx(1,2,3));把栈帧中的对象创建后复制到vector中对应的内存中，调用了复制构造函数
    constructed -------v.push_back(vertx(4,5,6));同样先在栈帧中创建对象，调用构造
    copy constructed -------v.push_back(vertx(4,5,6));此时vector满了，因此需要将vector中的对象复制到新内存中，调用复制构造函数
    copy constructed ------v.push_back(vertx(4,5,6));再把栈帧创建的对象复制到新内存的位置，调用复制构造函数
    constructed ------v.push_back(vertx(7,8,9));同上，只不过这次复制了两次，因为vector满了，所以需要扩容，扩容时复制两次，然后main栈帧中的对象也要复制到新内存中，总共复制三个对象
    copy constructed
    copy constructed
    copy constructed*/

    /*--------优化1-------提前分配好足够内存，可以减少扩容次数，但要提前知道所需内存大小，这样复制就会少，否则会浪费空间*/
    /*
    std::vector<vertx> v2;
    v2.reserve(3);
    v2.push_back(vertx(1,2,3));
    v2.push_back(vertx(4,5,6));
    v2.push_back(vertx(7,8,9));*/
    /*运行结果：现在只要栈帧中创建对象，调用构造，然后复制到vector中，没有扩容，因此每次都是构造一次复制一次,复制次数变线性了
    constructed
    copy constructed
    constructed
    copy constructed
    constructed
    copy constructed
    */

   /*--------优化2-------使用emplace_back，emplace_back直接在vector中构造对象，省去了复制，但emplace_back只能emplace对象，不能emplace对象指针*/
   /*std::vector<vertx> v3;
   v3.reserve(3);
   v3.emplace_back(1,2,3);
   v3.emplace_back(4,5,6);
   v3.emplace_back(7,8,9);*/
   //v3.emplace_back(vertx(7,8,9)); 它的参数是构造函数的参数，直接在vector内存那创建对象，不能传vertx对象,否则就和push_back一样了
   /*运行结果：一次复制也没用了，直接在vector内存中创建对象，因此只调用了构造函数三次
   constructed
   constructed
   constructed
   */

    /*resize与reserve的区别：
    1.vector的reserve增加了vector的capacity，但是它的size没有改变！而resize改变了vector的capacity同时也增加了它的size！
    2、reserve是容器预留空间，但在空间内不真正创建元素对象，所以在没有添加新的对象之前，不能引用容器内的元素。加入新的元素时，要调用push_back()/insert()函数。
    3、resize是改变容器的大小，且在创建对象，因此，调用这个函数之后，就可以引用容器内的对象了，因此当加入新的元素时，用operator[]操作符，或者用迭代器来引用元素对象。此时再调用push_back()函数，是加在这个新的空间后面的。
    4、两个函数的参数形式也有区别的，reserve函数之后一个参数，即需要预留的容器的空间；resize函数可以有两个参数，第一个参数是容器新的大小，第二个参数是要加入容器中的新元素，如果这个参数被省略，那么就调用元素对象的默认构造函数。
    */
    v.resize(3);
    /*运行结果：
    default constructed
    default constructed
    default constructed
    */
    return 0;
}
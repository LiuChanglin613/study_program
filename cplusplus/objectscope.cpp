#include <iostream>


class Entity{
    public:
        Entity(){
            std::cout << "Created Entity!" << std::endl;
        }
        ~Entity(){
            std::cout << "Destroyed Entity!" << std::endl;
        }
};
class scoped_ptr{
    public:
        scoped_ptr(Entity* p){
            m_ptr = p;
        }
        ~scoped_ptr(){
            delete m_ptr;
        }
    private:
        Entity* m_ptr;
};

int main(){
    /*-----------------1-------------------
    {
        Entity e; //这是在栈内存中创建的
    }*/
//运行到这此类就调用析构了，一出作用域
//--------------------2---------------------
    {
        Entity* e = new Entity(); //在堆内存中创建
    }
    

    //运行到这都没有调用析构函数,程序结束也没有释放

/*-------------------3---------------------
    //如果我们想在作用域中创建堆上的类，而出作用域自动delete呢，我们可以封装一个类
    {
        scoped_ptr p=new Entity(); //这里有隐式转换
        
    }
    // 出作用域后,p会自动delete在堆上创建的entity
    //因为p是在栈上创建的，出作用域后会调用scoped_ptr的析构函数，而析构函数中会delete在堆上创建的entity
    */
    return 0;
}
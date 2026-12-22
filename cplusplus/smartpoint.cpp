#include <iostream>
#include <memory>
class Entity {
public:
	Entity() {
		std::cout << "Created Entity!" << std::endl;
	}
    ~Entity(){
        std::cout << "Destroyed Entity!" << std::endl;
    }
    void print(){}

    
};
int main()
{
    /*----------------------------1---------------------*/
    {
        std::unique_ptr<Entity> entity(new Entity()); // 方法1
        entity->print();
        std::unique_ptr<Entity> unique_entity = std::make_unique<Entity>(); // 方法2 推荐
        unique_entity->print();

        std::unique_ptr<Entity> entity2;//这只是创建一个指针
        // entity2 = unique_entity;会报错，不能复制
    }
    //跳出作用域后这些指针对应的堆空间都会自动释放，总共会有2个构建两个析构函数
    /*------------------------2------------------------------*/
    {
        std::shared_ptr<Entity> e0;
        {
            std::shared_ptr<Entity> shared_entity = std::make_shared<Entity>();
            e0 = shared_entity;// shared_entity指针的引用计数加1
        }

    }  //只有当此作用域结束的时候才释放shared_entity，因为一共有两个指针指向entity，只有计数为0的时候才释放   

    /*------------------------3------------------------------*/
    //如果想和共享指针一样指向同一个实例，且没有计数引用，那就需要使用weak_ptr
    {
        std::weak_ptr<Entity> weak_entity;
        {
            std::shared_ptr<Entity> shared_entity = std::make_shared<Entity>();
            weak_entity = shared_entity;
        }//此作用域结束，entity就会被释放，此时，weak_entity指向的是无效地址，不过能问它是否有效
        if (auto locked_entity = weak_entity.lock())
        {
            // weak_entity 指向的资源仍然有效
            locked_entity->print();
        }
        else
        {
            // weak_entity 指向的资源已无效
            std::cout << "Entity is no longer valid" << std::endl;
        }
    }
}

#include <iostream>
// --------------------static在类和结构体外-----------------------------
/*代表static修饰的函数和变量只在当前编译单元有效，其它编译单元无法访问，即别的文件无法extern到static修饰的变量和函数
 */

//-----------------local static--------------------

/*
void function(){
	static int i=0;  //因此感觉就是延长此局部变量的生存周期
	i++;
	std::cout<<i<<std::endl;
}


等价于下方代码,但上方的i只能函数内部访问，外部无法访问
int i=0;
void function(){
	i++;
	std::cout<<i<<std::endl;
}
*/

// 创建单例
/*
class Singleton{
private:
	static Singleton* s_Instance;
public:
	static Singleton& Get(){return *s_Instance;}
	void Hello(){}

};
Singleton*Singleton::s_Instance=nullptr;
----------------------------------------------
//局部静态变量让下方代码与上方等价
class Singleton{

public:
	static Singleton& Get()
	{
		static Singleton s_Instance;  //其实就是添加静态，让这个实例生命周期延长
		return s_Instance;
	}
	void Hello(){}
};*/

int main()
{
	// Singleton::Get().Hello();
	//	function();
	//	function();
	//	function();
	//	function();
	std::cin.get();
}
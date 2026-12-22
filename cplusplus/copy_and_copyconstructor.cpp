#include <iostream>
#include <cstring>
class String{
    char *str;
    unsigned int len;
    public:
    String(const char *s){
        len = strlen(s);
        str = new char[len+1];
        for(int i=0; i<len; i++){
            str[i] = s[i];
        }
        str[len] = '\0';
        std::cout << "constructor" << std::endl;
    }
    /*String(const String &other):str(other.str), len(other.len) //这是默认的拷贝构造函数
    { 
    }*/
    //String(const String& other)=delete;代表禁用复制构造
    String(const String& other){ //copy constructor
        len = other.len;
        str = new char[len+1];
        for(int i=0; i<len; i++){
            str[i] = other.str[i];
        }
        str[len] = '\0';
        std::cout << "copy constructor" << std::endl;
    }
    char& operator[](unsigned int index){
        return str[index];
    }
    friend std::ostream &operator<<(std::ostream &out, const String &s);
    ~String(){
        delete []str;
    }
};
std::ostream &operator<<(std::ostream &out, const String &s)
{
    out << s.str;
    return out;
}

void PrintString(String s){ //这里调用时会调用拷贝构造函数，只要加上引用就不会拷贝，能提高效率
    std::cout << s << std::endl;
}
int main(){
    //浅拷贝：只复制指针，不复制指针所指向的数据。因此，两个指针指向同一块内存。如果其中一个指针修改了数据，会影响到另一个指针。
    //深拷贝：不仅复制指针，还复制指针所指向的数据，确保两个对象的数据是独立的。修改一个对象的数据不会影响另一个对象。
    /* ----------------------浅拷贝----------------------------------
    int a=5;
    int b = a; //这里拷贝的就是只是值,b和a是独立的
    String* s1= new String("hello");
    String *s2 = s1; //这里拷贝的是指针，即两个指针指向的是相同的内存。运行会报错，因为会调用两次delete相同的内存
    
    */

    /*-------------------------重写复制构造函数，实现深拷贝-------------------------
    String s1="hello"; //隐式转换了
    String s2 = s1;    // copy constructor  这里调用了复制构造函数，默认是浅拷贝的，即指针拷贝的是指针，而不是拷贝数据 因为我重写了此函数，所以是深拷贝了。
    s2[1]='a';
    std::cout << s2 << std::endl; //hallo
    std::cout << s1 << std::endl; //hello
    return 0;
    */
   //-------------------------引用参数，不会拷贝，能提高效率-------------------------
   String s1="hello";
   String s2 = s1;//调用拷贝
   PrintString(s1); //调用拷贝
   PrintString(s2); //调用拷贝  //函数形参加上引用就不会调用拷贝构造了
   return 0;
}
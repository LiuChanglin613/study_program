#include <iostream>
#include <string>
#include <fstream>
#include <optional>
std::string read_fileas_string(const std::string &path)
{
    std::ifstream infile(path);
    if (infile)
    {
        std::string content;
        // 读文件
        infile.close();
        return content;
    }
    return "";  //失败就返回空字符串，那如果文件内容本来就是空的，就会混淆
}
//那么怎样才知道读取有没有成功呢,下方是一种解决方式
std::string read_fileas_string1_1(const std::string &path,bool &sucess)
{
    std::ifstream infile(path);
    if (infile)
    {
        std::string content;
        // 读文件
        infile.close();
        sucess = true;
        return content;
    }
    sucess = false;
    return ""; // 失败就返回空字符串，那如果文件内容本来就是空的，就会混淆
}

//下方是c++17引入的新特性，就更加简便了
std::optional<std::string> read_fileas_string1(const std::string& path)
{
    std::ifstream infile(path);
    if (infile)
    {
        std::string content;
       //读文件
        infile.close();
        return content;
    }
    return {};
}


int main()
{
    std::optional<std::string> content = read_fileas_string1("test.txt");
    if (content)
    {
        std::cout << "打开文件成功" << std::endl;
        std::cout << *content << std::endl;
    }
    else
    {
        std::cout << "打开文件失败" << std::endl;
    }


    //----------------------------
    std::optional<std::string> data = read_fileas_string1("test.txt");
    std::string value=data.value_or("文件不存在呀！");//获取值，如果为空就返回默认值
    std::cout<<value<<std::endl;//文件不存在会输出默认值
    if(data.has_value())
    {
        std::cout<<"文件存在"<<std::endl;

    }else{
        std::cout<<"文件不存在"<<std::endl;
    }


}

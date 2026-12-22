#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <algorithm>

// 分类结构体
struct Catalog
{
    char Key[20];     // 分类编号
    char Caption[80]; // 分类标题
    char Parent[20];  // 父类编号

    Catalog()
    {
        std::memset(Key, 0, sizeof(Key));
        std::memset(Caption, 0, sizeof(Caption));
        std::memset(Parent, 0, sizeof(Parent));
    }
};

// 全局变量
std::vector<Catalog> nodes;

// 根据分类编号查找索引
int findIndexByKey(const std::string &key)
{
    for (size_t i = 0; i < nodes.size(); ++i)
    {
        if (key == nodes[i].Key)
        {
            return static_cast<int>(i);
        }
    }
    return -1; // 未找到返回-1
}

// 添加分类
void addCatalog()
{
    std::cout << "请输入新分类（编号、标题、父类编号），输入 '#' 停止添加：\n";
    while (true)
    {
        Catalog newCatalog;
        std::string input;

        std::cout << "编号: ";
        std::cin >> input;
        if (input == "#")
        {
            std::cout << "添加操作已结束\n";
            break;
        }
        std::strncpy(newCatalog.Key, input.c_str(), sizeof(newCatalog.Key) - 1);

        std::cout << "标题: ";
        std::cin.ignore();
        std::getline(std::cin, input);
        std::strncpy(newCatalog.Caption, input.c_str(), sizeof(newCatalog.Caption) - 1);

        std::cout << "父类编号: ";
        std::cin >> input;
        std::strncpy(newCatalog.Parent, input.c_str(), sizeof(newCatalog.Parent) - 1);

        nodes.push_back(newCatalog);
        std::cout << "分类添加成功。\n";
    }
}

// 删除分类
void deleteCatalog()
{
    std::cout << "请输入要删除的分类编号: ";
    std::string key;
    std::cin >> key;

    int index = findIndexByKey(key);
    if (index == -1)
    {
        std::cout << "分类不存在！\n";
        return;
    }

    // 检查是否有子分类
    bool hasChildren = false;
    for (const auto &node : nodes)
    {
        if (std::string(node.Parent) == key)
        {
            hasChildren = true;
            break;
        }
    }

    if (hasChildren)
    {
        std::cout << "分类下有子分类，无法删除！\n";
        return;
    }

    nodes.erase(nodes.begin() + index);
    std::cout << "分类删除成功。\n";
}

// 修改分类
void alterCatalog()
{
    std::cout << "请输入要修改的分类编号: ";
    std::string key;
    std::cin >> key;

    int index = findIndexByKey(key);
    if (index == -1)
    {
        std::cout << "分类不存在！\n";
        return;
    }

    std::cout << "当前分类信息:\n";
    std::cout << "编号: " << nodes[index].Key << "\n";
    std::cout << "标题: " << nodes[index].Caption << "\n";
    std::cout << "父类编号: " << nodes[index].Parent << "\n";

    std::string input;
    std::cout << "请输入新的编号（指定 # 保持原编号）: ";
    std::cin >> input;
    if (input != "#")
    {
        std::strncpy(nodes[index].Key, input.c_str(), sizeof(nodes[index].Key) - 1);
    }

    std::cout << "请输入新的标题（指定 # 保持原标题）: ";
    std::cin.ignore();
    std::getline(std::cin, input);
    if (input != "#")
    {
        std::strncpy(nodes[index].Caption, input.c_str(), sizeof(nodes[index].Caption) - 1);
    }

    std::cout << "请输入新的父类编号（指定 # 保持原父类编号）: ";
    std::cin >> input;
    if (input != "#")
    {
        std::strncpy(nodes[index].Parent, input.c_str(), sizeof(nodes[index].Parent) - 1);
    }

    std::cout << "分类修改成功。\n";
}

// 打印分类信息
void printCatalog()
{
    std::cout << std::left << std::setw(10) << "编号"
              << std::setw(40) << "标题"
              << std::setw(15) << "父类编号" << std::endl;
    std::cout << std::string(65, '-') << std::endl;
    for (const auto &node : nodes)
    {
        std::cout << std::left << std::setw(10) << node.Key
                  << std::setw(40) << node.Caption
                  << std::setw(15) << node.Parent << std::endl;
    }
}

// 递归输出分类树（前序遍历）
void PreOrder(int index, int level)
{
    // 打印当前节点
    std::cout << std::string(level * 4, ' ') << "|-- " << nodes[index].Caption
              << " (" << nodes[index].Key << ")" << std::endl;

    // 递归打印子节点
    for (size_t i = 0; i < nodes.size(); ++i)
    {
        if (std::strcmp(nodes[i].Parent, nodes[index].Key) == 0)
        {
            PreOrder(static_cast<int>(i), level + 1);
        }
    }
}

// 打印分类树
void PrintCatalogTree()
{
    for (size_t i = 0; i < nodes.size(); ++i)
    {
        if (std::strcmp(nodes[i].Parent, "-1") == 0)
        {
            // 从根节点开始递归打印树
            PreOrder(static_cast<int>(i), 0);
        }
    }
}

// 创建分类树（双亲表示法）
void CreateCatalogTree()
{
    // 此函数将调用PrintCatalogTree，打印树状分类结构
    PrintCatalogTree();
}

// 从文件加载分类信息
void loadFromFile(const std::string &filename)
{
    std::ifstream infile(filename, std::ios::binary);
    if (!infile)
    {
        std::cout << "无法打开文件 " << filename << "！\n";
        return;
    }
    nodes.clear();
    Catalog temp;
    while (infile.read(reinterpret_cast<char *>(&temp), sizeof(Catalog)))
    {
        nodes.push_back(temp);
    }
    infile.close();
    std::cout << "分类信息已从文件加载。\n";
}

// 保存分类信息到文件
void saveToFile(const std::string &filename)
{
    std::ofstream outfile(filename, std::ios::binary);
    if (!outfile)
    {
        std::cout << "无法创建文件 " << filename << "！\n";
        return;
    }

    for (const auto &node : nodes)
    {
        outfile.write(reinterpret_cast<const char *>(&node), sizeof(Catalog));
    }
    outfile.close();
    std::cout << "分类信息已保存到文件。\n";
}

int main()
{
    std::string filename = "catalog3.dat";
    int choice;

    do
    {
        std::cout << "\n==============================\n";
        std::cout << "        分类管理系统         \n";
        std::cout << "==============================\n";
        std::cout << " 1. 增加分类\n";
        std::cout << " 2. 输出分类\n";
        std::cout << " 3. 输出树形分类树\n";
        std::cout << " 4. 修改分类\n";
        std::cout << " 5. 删除分类\n";
        std::cout << " 6. 从文件加载分类\n";
        std::cout << " 7. 保存分类到文件\n";
        std::cout << " 0. 退出\n";
        std::cout << "==============================\n";
        std::cout << "请输入您的选择: ";
        std::cin >> choice;

        switch (choice)
        {
        case 1:
            addCatalog();
            break;
        case 2:
            printCatalog();
            break;
        case 3:
            CreateCatalogTree();
            break;
        case 4:
            alterCatalog();
            break;
        case 5:
            deleteCatalog();
            break;

        case 6:
            loadFromFile(filename);
            break;
        case 7:
            saveToFile(filename);
            break;
        case 0:
            std::cout << "退出程序\n";
            break;
        default:
            std::cout << "无效选择，请重新输入。\n";
        }
    } while (choice != 0);

    return 0;
}

// 可以自己定义一些全局变量、引用头文件
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <cassert>

enum class type_name
{
    FIRE,
    WATER,
    GRASS,
    ELECTRIC,
    FLYING,
    GROUND,
    DRAGON
};

std::unordered_map<std::string, type_name> table{{"fire", type_name::FIRE},     {"water", type_name::WATER},
                                                 {"grass", type_name::GRASS},   {"electric", type_name::ELECTRIC},
                                                 {"flying", type_name::FLYING}, {"ground", type_name::GROUND},
                                                 {"dragon", type_name::DRAGON}};

class BasicException
{
protected:
    // 可以自己定义所需要的成员
    std::string message;

public:
    explicit BasicException(std::string _message) : message(_message)
    {
        // 用错误信息初始化
    }

    virtual const char *what() const noexcept
    {
        // return: 错误信息字符串
        return message.c_str();
    }
};

class ArgumentException : public BasicException
{
public:
    explicit ArgumentException(std::string _message) : BasicException(_message) {}
};

class IteratorException : public BasicException
{
public:
    explicit IteratorException(std::string _message) : BasicException(_message) {}
};

struct Pokemon
{
    // 设计你自己的宝可梦类！
    // 唯一要求：一定要有名为name id的两个public成员变量，评测时需要用到
    char name[12];
    int id;
    char type[80];
    Pokemon() = default;
    explicit Pokemon(const char *name_, int id_, const char *type_)
    {
        memset(name, 0, sizeof(name));
        memset(type, 0, sizeof(type));
        std::snprintf(name, sizeof(name), "%s", name_);
        std::snprintf(type, sizeof(type), "%s", type_);
        id = id_;
    }
    Pokemon(const Pokemon &obj)
    {
        std::snprintf(name, sizeof(name), "%s", obj.name);
        std::snprintf(type, sizeof(type), "%s", obj.type);
        id = obj.id;
    }
    friend bool operator<(const Pokemon &a, const Pokemon &b) { return a.id < b.id; }
    //...
};

class Pokedex
{
private:
    // 可以自己定义需要的成员
    std::fstream file_;
    std::map<int, Pokemon> dex;
    std::string file_name;

public:
    explicit Pokedex(const char *_fileName) : file_name(_fileName)
    {
        // TO DO: 构造函数，从名为_fileName的文件中读取数据（没有则创建）
        file_.open(_fileName, std::ios::in | std::ios::out | std::ios::binary);
        if (!file_)
        {
            file_.open(file_name, std::ios::out | std::ios::binary);
            file_.close();
            file_.open(_fileName, std::ios::in | std::ios::out | std::ios::binary);
        }
        int start_index = 0;
        file_.seekg(0, std::ios::end);
        int end_index = file_.tellg();
        file_.seekg(0, std::ios::beg);
        while (start_index + sizeof(Pokemon) <= end_index)
        {
            Pokemon reg;
            file_.seekg(start_index);
            file_.read(reinterpret_cast<char *>(&reg), sizeof(Pokemon));
            dex.emplace(reg.id, reg);
            start_index += sizeof(Pokemon);
        }
        file_.close();
    }

    ~Pokedex()
    {
        // TO DO: 析构函数
        file_.open(file_name, std::ios::out | std::ios::trunc | std::ios::binary);
        file_.seekp(0, std::ios::beg);
        for (auto index = dex.begin(); index != dex.end(); index++)
        {
            Pokemon temp = index->second;
            file_.write(reinterpret_cast<char *>(&temp), sizeof(Pokemon));
        }
        file_.close();
    }

    bool pokeAdd(const char *name, int id, const char *types)
    {
        // TO DO: 添加宝可梦
        // 返回是否添加成功
        for (int i = 0; i < std::strlen(name); i++)
        {
            if (!(name[i] >= 'a' && name[i] <= 'z') && !(name[i] >= 'A' && name[i] <= 'Z'))
            {
                std::string error = "Argument Error: PM Name Invalid (" + std::string(name) + ")";
                throw ArgumentException(error);
            }
        }
        if (id <= 0)
        {
            std::string error = "Argument Error: PM ID Invalid (" + std::to_string(id) + ")";
            throw ArgumentException(error);
        }
        int cursor = 0;
        std::string type = types;
        while (cursor < type.size())
        {
            int start_index = cursor;
            while (cursor < type.size() && type[cursor] != '#')
                cursor++;
            std::string name = type.substr(start_index, cursor - start_index);
            if (!table.count(name))
            {
                std::string error = "Argument Error: PM Type Invalid (" + name + ")";
                throw ArgumentException(error);
            }
            cursor++;
            start_index = cursor;
        }
        if (!dex.emplace(id, Pokemon(name, id, types)).second)
            return false;
        return true;
    }

    bool pokeDel(int id)
    {
        // TO DO: 删除对应宝可梦
        // return: 返回是否删除成功
        if (id <= 0)
        {
            std::string error = "Argument Error: PM ID Invalid (" + std::to_string(id) + ")";
            throw ArgumentException(error);
        }
        else
        {
            bool is_found = false;
            for (auto iter = dex.begin(); iter != dex.end(); iter++)
            {
                if (iter->first == id)
                {
                    is_found = true;
                    iter = dex.erase(iter);
                    break;
                }
            }
            if (!is_found)
                return false;
            return true;
        }
    }

    std::string pokeFind(int id) const
    {
        // TO DO: 查询id对应的宝可梦
        // return: 如果找到，返回宝可梦的name。否则返回字符串 "None"
        if (id <= 0)
        {
            std::string error = "Argument Error: PM ID Invalid (" + std::to_string(id) + ")";
            throw ArgumentException(error);
        }
        else
        {
            for (auto iter = dex.begin(); iter != dex.end(); iter++)
            {
                if (iter->first == id)
                {
                    return iter->second.name;
                }
            }
            return "None";
        }
    }

    std::string typeFind(const char *types) const
    {
        // TO DO: 查询属性包含了types中的属性的宝可梦
        // return: 如果找到，返回多行字符串。第一行为满足的宝可梦数量，
        //           接下来每一行为宝可梦的name，按id从小到大。
        //         如果找不到，返回字符串 "None"
        // 注意，types可能为多种属性，同样用 # 号分隔
        std::string ans;
        std::string record;
        std::vector<std::string> type_vec;
        int cursor = 0;
        std::string type = types;
        while (cursor < type.size())
        {
            int start_index = cursor;
            while (cursor < type.size() && type[cursor] != '#')
                cursor++;
            std::string name = type.substr(start_index, cursor - start_index);
            if (!table.count(name))
            {
                std::string error = "Argument Error: PM Type Invalid (" + name + ")";
                throw ArgumentException(error);
            }
            type_vec.push_back(name);
            cursor++;
            start_index = cursor;
        }
        int number = 0;
        for (auto iter = dex.begin(); iter != dex.end(); iter++)
        {
            std::unordered_set<std::string> types;
            cursor = 0;
            type = iter->second.type;
            while (cursor < type.size())
            {
                int start_index = cursor;
                while (cursor < type.size() && type[cursor] != '#')
                    cursor++;
                std::string name = type.substr(start_index, cursor - start_index);
                types.insert(name);
                cursor++;
                start_index = cursor;
            }
            bool is_contain = true;
            for (int j = 0; j < type_vec.size(); j++)
            {
                if (!types.count(type_vec[j]))
                {
                    is_contain = false;
                }
            }
            if (is_contain)
            {
                number++;
                record += std::string(iter->second.name) + "\n";
            }
        }
        if (!record.empty())
        {
            ans = std::to_string(number) + "\n" + record;
            ans.pop_back();
            return ans;
        }
        else
        {
            return "None";
        }
    }

    float attack(const char *type, int id) const
    {
        // TO DO: 伤害倍率计算
        // return: 返回id对应的宝可梦受到属性type的攻击的伤害倍率。
        // 如果id对应不存在宝可梦，返回 -1
        // 这里type保证为单属性
        if (id <= 0)
        {
            std::string error = "Argument Error: PM ID Invalid (" + std::to_string(id) + ")";
            throw ArgumentException(error);
        }
        std::string type_ = type;
        auto finding = table.find(type_);
        if (finding == table.end())
        {
            std::string error = "Argument Error: PM Type Invalid (" + type_ + ")";
            throw ArgumentException(error);
        }
        for (auto iter = dex.begin(); iter != dex.end(); iter++)
        {
            if (iter->second.id == id)
            {
                std::unordered_set<type_name> types;
                int cursor = 0;
                std::string type = iter->second.type;
                while (cursor < type.size())
                {
                    int start_index = cursor;
                    while (cursor < type.size() && type[cursor] != '#')
                        cursor++;
                    std::string name = type.substr(start_index, cursor - start_index);
                    types.insert(table[name]);
                    cursor++;
                    start_index = cursor;
                }
                float multiply = 1.0;
                switch (finding->second)
                {
                    case type_name::FIRE: {
                        if (types.count(type_name::FIRE))
                            multiply *= 0.5;
                        if (types.count(type_name::WATER))
                            multiply *= 0.5;
                        if (types.count(type_name::GRASS))
                            multiply *= 2.0;
                        if (types.count(type_name::DRAGON))
                            multiply *= 0.5;
                        break;
                    }
                    case type_name::WATER: {
                        if (types.count(type_name::FIRE))
                            multiply *= 2.0;
                        if (types.count(type_name::WATER))
                            multiply *= 0.5;
                        if (types.count(type_name::GRASS))
                            multiply *= 0.5;
                        if (types.count(type_name::GROUND))
                            multiply *= 2.0;
                        if (types.count(type_name::DRAGON))
                            multiply *= 0.5;
                        break;
                    }
                    case type_name::GRASS: {
                        if (types.count(type_name::FIRE))
                            multiply *= 0.5;
                        if (types.count(type_name::WATER))
                            multiply *= 2.0;
                        if (types.count(type_name::GRASS))
                            multiply *= 0.5;
                        if (types.count(type_name::FLYING))
                            multiply *= 0.5;
                        if (types.count(type_name::GROUND))
                            multiply *= 2.0;
                        if (types.count(type_name::DRAGON))
                            multiply *= 0.5;
                        break;
                    }
                    case type_name::ELECTRIC: {
                        if (types.count(type_name::WATER))
                            multiply *= 2.0;
                        if (types.count(type_name::GRASS))
                            multiply *= 0.5;
                        if (types.count(type_name::FLYING))
                            multiply *= 2.0;
                        if (types.count(type_name::GROUND))
                            multiply *= 0;
                        if (types.count(type_name::DRAGON))
                            multiply *= 0.5;
                        break;
                    }
                    case type_name::FLYING: {
                        if (types.count(type_name::GRASS))
                            multiply *= 2.0;
                        if (types.count(type_name::ELECTRIC))
                            multiply *= 0.5;
                        break;
                    }
                    case type_name::GROUND: {
                        if (types.count(type_name::FIRE))
                            multiply *= 2.0;
                        if (types.count(type_name::GRASS))
                            multiply *= 0.5;
                        if (types.count(type_name::FLYING))
                            multiply *= 0;
                        if (types.count(type_name::ELECTRIC))
                            multiply *= 2.0;
                        break;
                    }
                    case type_name::DRAGON: {
                        if (types.count(type_name::DRAGON))
                            multiply *= 2.0;
                        break;
                    }
                }
                return multiply;
            }
        }
        return -1;
    }

    int catchTry() const
    {
        // TO DO: 全图鉴捕获尝试
        // return: 按照前文过程最后能拥有的宝可梦数量。
        if (dex.empty()) return 0;
        std::vector<Pokemon> having_;
        std::unordered_map<int, bool> is_catch;
        for (auto iter = dex.begin(); iter != dex.end(); iter++)
        {
            is_catch.emplace(iter->first, false);
        }
        having_.push_back(dex.begin()->second);
        is_catch[dex.begin()->first] = true;
        for (int i = 0; i < having_.size(); i++)
        {
            std::unordered_set<std::string> types;
            int cursor = 0;
            std::string type = having_[i].type;
            while (cursor < type.size())
            {
                int start_index = cursor;
                while (cursor < type.size() && type[cursor] != '#')
                    cursor++;
                std::string name = type.substr(start_index, cursor - start_index);
                types.insert(name);
                cursor++;
                start_index = cursor;
            }
            for (auto j = dex.begin(); j != dex.end(); j++)
            {
                if (!is_catch[j->first])
                {
                    for (auto k = types.begin(); k != types.end(); k++)
                    {
                        if (attack(k->c_str(), j->first) >= 2)
                        {
                            is_catch[j->first] = true;
                            having_.push_back(j->second);
                            break;
                        }
                    }
                }
            }
        }
        return having_.size();
    }

    struct iterator
    {
        // 可以自己定义所需要的成员
    private:
        std::map<int, Pokemon>::iterator parent;
        Pokedex *parent_dex;

    public:
        iterator(std::map<int, Pokemon>::iterator parent_, Pokedex *parent_dex_) :
            parent(parent_), parent_dex(parent_dex_)
        {
        }
        iterator &operator++()
        {
            // TO DO: ++迭代器
            if (parent == parent_dex->dex.end())
            {
                throw IteratorException("Iterator Error: Invalid Iterator");
            }
            parent++;
            return *this;
        }
        iterator &operator--()
        {
            // TO DO: --迭代器
            if (parent == parent_dex->dex.begin())
            {
                throw IteratorException("Iterator Error: Invalid Iterator");
            }
            parent--;
            return *this;
        }
        iterator operator++(int)
        {
            // TO DO: 迭代器++
            if (parent == parent_dex->dex.end())
            {
                throw IteratorException("Iterator Error: Invalid Iterator");
            }
            auto temp = *this;
            parent++;
            return temp;
        }
        iterator operator--(int)
        {
            
            // TO DO: 迭代器--
            if (parent == parent_dex->dex.begin())
            {
                throw IteratorException("Iterator Error: Invalid Iterator");
            }
            auto temp = *this;
            parent--;
            return temp;
        }
        iterator &operator=(const iterator &rhs)
        {
            // TO DO: 迭代器赋值
            parent = rhs.parent;
            parent_dex = rhs.parent_dex;
            return *this;
        }
        bool operator==(const iterator &rhs) const
        {
            // TO DO: 判断迭代器是否指向同一位置
            if (parent == rhs.parent && parent_dex == rhs.parent_dex)
                return true;
            return false;
        }
        bool operator!=(const iterator &rhs) const
        {
            // TO DO: 不等号
            return !(*this == rhs);
        }
        Pokemon &operator*() const
        {
            // TO DO: * 运算符
            
            if (parent == parent_dex->dex.end())
            {
                throw IteratorException("Iterator Error: Dereference Error");
            }
            return parent->second;
        }
        /**
         * for the support of it->first.
         * See
         * <http://kelvinh.github.io/blog/2013/11/20/overloading-of-member-access-operator-dash-greater-than-symbol-in-cpp/>
         * for help.
         */
        Pokemon *operator->() const
        {
            
            // TO DO: -> 运算符
            if (parent == parent_dex->dex.end())
            {
                throw IteratorException("Iterator Error: Dereference Error");
            }
            return &(parent->second);
        }
    };

    iterator begin()
    {
        // return: 返回指向图鉴头部的迭代器
        return iterator(dex.begin(), this);
    }

    iterator end()
    {
        // return: 返回指向图鉴尾部的迭代器。
        // 准确的说，是“最后的一个元素”的后面，指向的内容为空，详情可以去了解标准库容器的 end()
        return iterator(dex.end(), this);
    }
};

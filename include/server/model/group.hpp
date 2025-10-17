#ifndef GROUP_H
#define GROUP_H

#include <string>
#include <vector>
#include"groupuser.hpp"

using namespace std;
// User表的ORM类
class Group
{
private:
    int id;
    string name;
    string desc;
    vector<GroupUser> users; // 从数据库查出来的成员放到容器中
public:
    Group(int id = -1, string name = "", string desc = "")
    {
        this->id = id;
        this->name = name;
        this->desc = desc;
    }
    void setId(int id) { this->id = id; }
    void setName(string name) { this->name = name; }
    void setdesc(string desc) { this->desc = desc; }

    int getId() { return this->id; }
    string getName() { return this->name; }
    string getdesc() { return this->desc; }
    vector<GroupUser> &getUsers() { return this->users; }
};

#endif
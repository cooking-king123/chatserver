#ifndef GROUPUSER_H
#define GROUPUSER_H

#include "user.hpp"

//群组中用户的角色信息，直接继承User
class GroupUser : public User
{
public:
    void setRole(string role) { this->role = role; }
    string getRole() { return this->role; }

private:
    string role;
};

#endif
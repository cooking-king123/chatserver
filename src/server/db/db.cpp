#include "db.h"
#include <muduo/base/Logging.h> //使用muduo库的日志
                                // 数据库配置信息
static string server = "127.0.0.1";
static string user = "root";
static string password = "123456";
static string dbname = "chat";

// 初始化数据库连接
MySQL::MySQL()
{
    _conn = mysql_init(nullptr);
}
MySQL::~MySQL()
{
    if (_conn != nullptr)
    {
        mysql_close(_conn);
    }
}
// 连接数据库
bool MySQL::connect()
{
    MYSQL *p = mysql_real_connect(_conn, server.c_str(), user.c_str(),
                                  password.c_str(), dbname.c_str(), 3306, nullptr, 0);
    if (p != nullptr)
    {
        // 设置中文
        mysql_query(_conn, "set names gbk");
        LOG_INFO <<"connect mysql success!";
    }
    return p;
}

// 更新操作
bool MySQL::update(string sql)
{
    if (mysql_query(_conn, sql.c_str()))
    {
        LOG_INFO << __FILE__ << ":" << __LINE__ << ":" << sql << "更新失败！";
        return false;
    }
    return true;
}

// 查询操作
/*
MYSQL_RES *MySQL::query(string sql)
{
    if (mysql_query(_conn, sql.c_str()))
    {
        LOG_INFO << __FILE__ << ":" << __LINE__ << ":" << sql << "更新失败！";
        return nullptr;
    }
    return mysql_use_result(_conn);
}
*/
MYSQL_RES *MySQL::query(string sql)
{
    if (mysql_query(_conn, sql.c_str()))
    {
        LOG_INFO << __FILE__ << ":" << __LINE__ << ":" << sql << "查询失败！错误: " << mysql_error(_conn);
        return nullptr;
    }
    
    MYSQL_RES *result = mysql_use_result(_conn);
    if (result == nullptr) {
        // 即使mysql_query成功，mysql_use_result也可能返回null
        // 这可能是因为查询没有返回结果集（比如空结果）
        LOG_INFO << "查询成功但没有返回结果集或结果集为空: " << sql;
    }
    return result;
}
//获取连接
    MYSQL* MySQL::getConnection()
    {
        return _conn;
    }
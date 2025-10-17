#include"json.hpp"

using json=nlohmann::json;

#include<iostream>
#include<vector>
#include<map>
#include<string>
using namespace std;


//json序列化示例1
string fun1(){
    json js;
    js["msg_type"]=2;
    js["from"]="liugg";
    js["to"]="lizi";
    js["msg"]="Helow";
    //转成字符串
    string sendBuf=js.dump();

    //cout<<sendBuf.c_str()<<endl;
    return sendBuf;
}

//json序列化示例2
string func2()
{
    json js;
    //添加数组
    js["id"]={1,2,3,4};
    //添加key_value
    js["name"]="zhangsan";
    //添加对象
    js["msg"]["zhangsan"]="hello12";
    js["msg"]["lisi"]="hello12345";
    //上面等同于下面
    js["msg"]={{"zhangsan","hello12"},{"lisi","hello12345"}};
   // cout<<js<<endl;
    return js.dump();
}
string func3()
{
    json js;
    //直接序列化一个容器
    vector<int>vec;
    vec.push_back(1);
    vec.push_back(2);
    vec.push_back(5);

    js["list"]=vec;

    //序列化一个map
    map<int,string>m;
    m.insert({1,"黄山"});
    m.insert({2,"华山"});
    m.insert({3,"泰山"});

    js["path"]=m;

    string sendBuf=js.dump();
   // cout<<sendBuf<<endl;
    return sendBuf;

}

int main()
{
    string recBuf=func3();//接收序列化
    json jsbuf=json::parse(recBuf);//反序列化 数据对象（看作容器）
   // cout<<jsbuf["msg_type"]<<endl;

   //cout<<jsbuf["id"]<<endl;
   //cout<<jsbuf["msg"]<<endl;

   vector<int> vec=jsbuf["list"];
   for(int &v:vec){
    cout<<v<<" ";
   }cout<<endl;

   map<int,string>mymap=jsbuf["path"];
   for(auto &p:mymap){
    cout<<p.first<<" "<<p.second<<endl;
   }
   cout<<endl;
}
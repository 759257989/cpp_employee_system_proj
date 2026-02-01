// .h文件用于声明接口，
// 头文件让编译器在编译前就知道类型和函数长什么样，
// 从而支持分模块编译和大型工程协作。

#pragma once // 防止头文件被重复包含，保证一个头文件在一次编译过程中只会被包含（展开）一次，防止重复定义。
#include<iostream>
#include "worker.h"
#include "employee.h"
#include "manager.h"
#include "boss.h"
using namespace std;
#include<fstream>
#define FILENAME "empFile.txt"

class WorkerManager
{
public:
    int m_EmpNum; // 记录职工人数
    Worker** m_EmpArray; // 职工数组指针
    bool m_FileIsEmpty; // 文件是否为空
    
    WorkerManager();
    ~WorkerManager(); 
    void showMenu(); 
    void exitSystem();
    void addEmp();
    void save();// 保存文件
    int getEmpNum();// 获取文件中的职工人数
    void initEmp();// 初始化员工
    void showEmp();// 显示职工
    void delEmp();// 删除职工
    int isExist(int id);// 判断职工是否存在
    void modifyEmp();// 修改职工
    void findEmp();// 查找职工
    void sortEmp();// 排序职工
    void cleanFile();// 清空文件

};
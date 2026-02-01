#include "workerManager.h"

WorkerManager::WorkerManager() // WorkerManager 类的构造函数的“类外定义”
{
    ifstream ifs;
    ifs.open(FILENAME, ios::in);//文件输入流对象，读文件
    // 文件不存在
    if (!ifs.is_open()){
        this->m_EmpNum = 0;
        this->m_EmpArray = NULL;
        this->m_FileIsEmpty = true;
        ifs.close();
        return;
    }

    // 文件存在但为空
    char ch;
    ifs >> ch;
    if (ifs.eof()) {
        this->m_EmpNum = 0;
        this->m_EmpArray = NULL;
        this->m_FileIsEmpty = true;
        ifs.close();
        return;
    }

    // 文件不为空
    int num = this->getEmpNum();
    this->m_EmpNum = num;
    this->m_EmpArray = new Worker * [this->m_EmpNum];
    this->m_FileIsEmpty = false;
    this->initEmp();
}
WorkerManager::~WorkerManager()
{
    if(this->m_EmpArray != NULL) {
        for (int i = 0; i < this->m_EmpNum; i++) {
            delete this->m_EmpArray[i];
            this->m_EmpArray[i] = NULL;
        }
        delete[] this->m_EmpArray;
        this->m_EmpArray = NULL;
    }
}
void WorkerManager::initEmp(){
    ifstream ifs;
    ifs.open(FILENAME, ios::in);//文件输入流对象，读文件
    int id;
    string name;
    int dId;
    int index = 0;

    while (ifs>>id && ifs>>name && ifs>>dId){
        Worker* worker = NULL;

        if (dId == 1) {
            worker = new Employee(id, name, dId);
        }
        else if (dId == 2) {
            worker = new Manager(id, name, dId);
        }
        else {
            worker = new Boss(id, name, dId);
        }
        this->m_EmpArray[index] = worker;
        index++;
    }
    ifs.close();

}
void WorkerManager::showMenu()
{
    cout << "-----------------职工管理系统-----------------" << endl;
    cout << "欢迎使用职工管理系统" << endl;
    cout << "0.退出管理程序" << endl;
    cout << "1.增加职工信息" << endl;
    cout << "2.显示职工信息" << endl;
    cout << "3.删除离职职工" << endl;
    cout << "4.修改职工信息" << endl;
    cout << "5.查找职工信息" << endl;
    cout << "6.按照编号排序" << endl;
    cout << "7.清空所有文档" << endl;
    cout << "----------------------------------------------" << endl;
}

void WorkerManager::exitSystem()
{
    cout << "欢迎下次使用" << endl;
    system("pause");
    exit(0);
}
void WorkerManager::save(){
    ofstream ofs;
    ofs.open(FILENAME, ios::out);//文件输出流对象，写文件
    for(int i=0;i<this->m_EmpNum;i++){
        ofs<<this->m_EmpArray[i]->m_Id<<" "
            <<this->m_EmpArray[i]->m_Name<<" "
            <<this->m_EmpArray[i]->m_DeptId<<endl;
    
    }
    ofs.close();
}

void WorkerManager::addEmp()
{
    cout << "增加职工信息" << endl;
    cout << "请输入增加职工的数量：" << endl;
    int addNum = 0;
    cin >> addNum;
    if (addNum > 0) {
        // 计算添加新空间的大小
        int newSize = this->m_EmpNum + addNum;
        // 开辟新空间
        Worker** newSpace = new Worker * [newSize];
        // 将原有数据搬到新空间下
        if (this->m_EmpArray != NULL) {
            for (int i = 0; i < this->m_EmpNum; i++) {
                newSpace[i] = this->m_EmpArray[i];
            }
        }
        // 批量添加新数据
        for (int i = 0; i < addNum; i++) {
            int id;
            string name;
            int dSelect;

            cout << "请输入第 " << i + 1 << " 个新职工的编号：" << endl;
            cin >> id;
            cout << "请输入第 " << i + 1 << " 个新职工的姓名：" << endl;
            cin >> name;
            cout << "请选择该职工的岗位：" << endl;
            cout << "1.普通员工" << endl;
            cout << "2.经理" << endl;
            cout << "3.老板" << endl;
            cin >> dSelect;

            Worker* worker = NULL;
            switch (dSelect) {
                case 1:
                    worker = new Employee(id, name, 1);
                    break;
                case 2:
                    worker = new Manager(id, name, 2);
                    break;
                case 3:
                    worker = new Boss(id, name, 3);
                    break;
                default:
                    break;
            }
            // 将创建的职工对象，保存到数组中
            newSpace[this->m_EmpNum + i] = worker;
        }
        // 释放原有空间, delete 一个数组 【】
        delete[] this->m_EmpArray;
        // 更改新空间的指向
        this->m_EmpArray = newSpace;
        // 更新新的职工人数
        this->m_EmpNum = newSize;

        cout << "成功添加 " << addNum << " 名新职工！" << endl;
        // 保存文件
        this->save();
    }
    else {
        cout << "输入有误！" << endl;
    }

    system("pause");
    system("cls");
}

int WorkerManager::getEmpNum(){
    ifstream ifs;
    ifs.open(FILENAME, ios::in);//文件输入流对象，读文件
    int id;
    string name;
    int dId;
    int num = 0;

    while (ifs>>id && ifs>>name && ifs>>dId){
        num++;
    }
    ifs.close();
    return num;
}

void WorkerManager::showEmp(){
    if(this->m_FileIsEmpty){
        cout<<"文件不存在或记录为空！"<<endl;
    }
    else{
        for(int i=0;i<this->m_EmpNum;i++){
            // 利用多态调用接口
            this->m_EmpArray[i]->showInfo();
        }
    }
    system("pause");    
    system("cls");
}

int WorkerManager::isExist(int id){
    int index = -1;
    for(int i=0;i<this->m_EmpNum;i++){
        if(this->m_EmpArray[i]->m_Id == id){
            index = i;
            break;
        }
    }
    return index;
}

void WorkerManager::delEmp(){
    if(this->m_FileIsEmpty){
        cout<<"文件不存在或记录为空！"<<endl;
        
    } else {
        cout<<"请输入想要删除的职工编号："<<endl;
        int id = 0;
        cin>>id;
        int index = this->isExist(id);
        if(index != -1){
            for(int i=index;i<this->m_EmpNum-1;i++){
                this->m_EmpArray[i] = this->m_EmpArray[i+1];
            }
            this->m_EmpNum--;
            this->save();
            cout<<"删除成功！"<<endl;
        } else{
            cout<<"删除失败，未找到该职工！"<<endl;

        }
    }
    system("pause");
    system("cls");
}

void WorkerManager::modifyEmp(){
    if (this->m_FileIsEmpty){
        cout << "文件不存在或记录为空！" << endl;

    }
    else {
        cout << "请输入想要修改的职工编号：" << endl;
        int id = 0;
        cin >> id;
        int index = this->isExist(id);
        if (index != -1) {
            // 找到职工
            delete this->m_EmpArray[index];

            int newId;
            string newName;
            int dSelect;

            cout << "请输入新的职工编号：" << endl;
            cin >> newId;
            cout << "请输入新的职工姓名：" << endl;
            cin >> newName;
            cout << "请选择该职工的岗位：" << endl;
            cout << "1.普通员工" << endl;
            cout << "2.经理" << endl;
            cout << "3.老板" << endl;
            cin >> dSelect;

            Worker* worker = NULL;
            switch (dSelect) {
                case 1:
                    worker = new Employee(newId, newName, 1);
                    break;
                case 2:
                    worker = new Manager(newId, newName, 2);
                    break;
                case 3:
                    worker = new Boss(newId, newName, 3);
                    break;
                default:
                    break;
            }
            this->m_EmpArray[index] = worker;
            this->save();
            cout << "修改成功！" << endl;
        }
        else {
            cout << "修改失败，未找到该职工！" << endl;

        }

    }
    system("pause");
    system("cls");
}

void WorkerManager::findEmp(){
    if (this->m_FileIsEmpty){
        cout << "文件不存在或记录为空！" << endl;

    }
    else {
        cout << "请输入查找方式：" << endl;
        cout << "1.按职工编号查找" << endl;
        cout << "2.按职工姓名查找" << endl;
        int select = 0;
        cin >> select;
        if (select == 1) {
            cout << "请输入想要查找的职工编号：" << endl;
            int id = 0;
            cin >> id;
            int index = this->isExist(id);
            if (index != -1) {
                cout << "查找成功，职工信息如下：" << endl;
                this->m_EmpArray[index]->showInfo();
            }
            else {
                cout << "查找失败，未找到该职工！" << endl;

            }
        } else if (select == 2){
            cout << "请输入想要查找的职工姓名：" << endl;
            string name;
            cin >> name;
            bool found = false;
            for (int i = 0; i < this->m_EmpNum; i++) {
                if (this->m_EmpArray[i]->m_Name == name) {
                    cout << "查找成功，职工信息如下：" << endl;
                    this->m_EmpArray[i]->showInfo();
                    found = true;
                }
            }
            if (!found) {
                cout << "查找失败，未找到该职工！" << endl;
            }
        } else {
            cout << "输入选项有误！" << endl;
        }
    }
    system("pause");
    system("cls");
}

void WorkerManager::sortEmp(){
    cout<<"请输入排序方式："<<endl;
    cout<<"1.按职工编号升序排序"<<endl;
    cout<<"2.按职工编号降序排序"<<endl;
    int select = 0;
    cin>>select;
    if (select == 1){
        // 升序排序
        for(int i=0;i<this->m_EmpNum-1;i++){
            for(int j=0;j<this->m_EmpNum-i-1;j++){
                if(this->m_EmpArray[j]->m_Id > this->m_EmpArray[j+1]->m_Id){
                    Worker* temp = this->m_EmpArray[j];
                    this->m_EmpArray[j] = this->m_EmpArray[j+1];
                    this->m_EmpArray[j+1] = temp;
                }
            }
        }
    } else if (select == 2){
        // 降序排序
        for(int i=0;i<this->m_EmpNum-1;i++){
            for(int j=0;j<this->m_EmpNum-i-1;j++){
                if(this->m_EmpArray[j]->m_Id < this->m_EmpArray[j+1]->m_Id){
                    Worker* temp = this->m_EmpArray[j];
                    this->m_EmpArray[j] = this->m_EmpArray[j+1];
                    this->m_EmpArray[j+1] = temp;
                }
            }
        }
    } else {
        cout<<"输入选项有误！"<<endl;
        system("pause");
        system("cls");
        return;
    }


    cout<<"排序成功！"<<endl;

    this->save();
    this->showEmp();
    system("pause");
    system("cls");
}

void WorkerManager::cleanFile(){
    cout<<"确认清空？"<<endl;
    cout<<"1.确认"<<endl;
    cout<<"2.取消"<<endl;
    int select = 0;
    cin>>select;
    if(select == 1){
        ofstream ofs;
        ofs.open(FILENAME, ios::trunc);//文件输出流对象，写文件
        ofs.close();

        if(this->m_EmpArray != NULL){
            for(int i=0;i<this->m_EmpNum;i++){
                delete this->m_EmpArray[i];
                this->m_EmpArray[i] = NULL;
            }
            delete[] this->m_EmpArray;
            this->m_EmpArray = NULL;
        }
        this->m_EmpNum = 0;
        this->m_FileIsEmpty = true;

        cout<<"清空成功！"<<endl;
    } else {
        return;
    }
    system("pause");
    system("cls");
}
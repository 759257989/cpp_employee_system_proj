#include<iostream>
using namespace std;
#include<string>
#include"workerManager.h"

int main(){

    WorkerManager wm;
    wm.showMenu();
    int choice = 0;
    while (true) {
        wm.showMenu();
        cout << "请输入您的选择：" << endl;
        cin >> choice;
        switch (choice) {
            case 0: 
                wm.exitSystem();
                break;
            case 1:
                wm.addEmp();
                break;
            case 2:
                wm.showEmp();
                break;
            case 3:
                wm.delEmp();
                break;
            case 4:
                wm.modifyEmp();
                break;
            case 5:
                wm.findEmp();
                break;
            case 6:
                wm.sortEmp();
                break;
            case 7:
                cout << "清空文档" << endl;
                break;
            default:
                system("cls");
                break;
        };
    };
    return 0;
    

}
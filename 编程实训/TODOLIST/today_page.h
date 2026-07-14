#ifndef TODAY_PAGE_H
#define TODAY_PAGE_H

#include <QWidget>
#include <QPainter>
#include<QPixmap>
#include<QPalette>
#include<QIcon>


#include <QFile>
#include <QDataStream>
#include <QCloseEvent>
#include <QMessageBox>
#include <QFont>
#include <QHBoxLayout>
#include <QPushButton>
#include <QSpacerItem>

#include <QListWidget>
#include <QListWidgetItem>

#include"mainwindow.h"

class MainWindow;  // 前向声明

namespace Ui {
class today_page;
}

class today_page : public QWidget
{
    Q_OBJECT

public:
    explicit today_page(QWidget *parent = 0);
    void setBackGound(int num);
    ~today_page();

    //添加待办任务的槽函数
public slots:
    void on_addButton_clicked();                // 加号按钮点击
    void on_inputBox_returnPressed();           // 回车键事件
    void onCompleteButtonClicked();             // 完成按钮点击
    void onDeleteButtonClicked();               // 删除按钮点击
    void saveTodosToFile();                     // 保存到文件

private slots:
    void on_backButton_clicked();
    void on_clear_todo_Button_clicked();
    void on_clear_todo_Button_2_clicked();
    void on_clearAllButton_clicked();
    void on_weatherButton_clicked();
    void on_DateButton_clicked();

private:
    Ui::today_page *ui;


    QString dataFilePath = "D:\\code\\code\\Cplusplus\\TODOLIST\\MyTODOList.txt";//存储任务清单的文件
    void setupListWidgets();//列表样式的设置
    void addTodoItem(const QString &text, bool isCompleted = false);//列表待办事项添加删除的处理
    void loadTodosFromFile();//从上一次存储的待办事项文件中加载待办事项，保证下一次打开页面仍存在上一次的事项
    void closeEvent(QCloseEvent *event) override;//控制页面正常关闭
    QWidget* createTodoWidget(const QString &text, bool isCompleted);//动态页面添加、删除列表内容的设计
    void moveToCompleted(QListWidgetItem *item);//将已完成事项移动到completionlist里面


private:
    MainWindow *Mainwindow;
};

#endif // TODAY_PAGE_H

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include<QString>

#include<today_page.h>
#include<prev_page.h>

class today_page;  // 前向声明
class prev_page;

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();
    int state=0;//判断是否要改变背景，当state为1时，表示创建新的todolist，state为2表示查看以往的todolist

private:
    Ui::MainWindow *ui;
    //按下按键转为今日的屏幕
private slots:
    void on_Today_Button_clicked();
    void on_Yester_Button__clicked();

private:
    today_page *TodayPage;
    prev_page *PrevPage;
    //设置背景图
    void setBackGound(int num);
};

#endif // MAINWINDOW_H

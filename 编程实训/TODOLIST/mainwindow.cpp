#include "mainwindow.h"
#include "ui_mainwindow.h"

#include"today_page.h"
#include"prev_page.h"


#include <QPainter>
#include<QPixmap>
#include<QPalette>
#include<QIcon>
#include<QDebug>


MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    //设置todolist的名称
    this->setWindowTitle("My TODO List");
    //设置窗口大小
    this->resize(1920,1320);
    //初始化背景
    setBackGound(this->state);
    //设置按钮图标
    ui->Today_Button->setIcon(QIcon(":/todolist.png"));
    //ui->Today_Button->setIconSize(50,50);
    ui->Today_Button->setStyleSheet("background-color:transparent");
    ui->Yester_Button_->setIcon(QIcon(":/todolist.png"));
    //ui->Today_Button->setIconSize(50,50);
    ui->Yester_Button_->setStyleSheet("background-color:transparent");
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow:: setBackGound(int num){
    //只要state发生改变，都要切换背景
    if(state==0){
        //创建照片对象
        QPixmap pixmap(":/new_background.png");
        //获取窗口大小
        QSize windowsSize=this->size();
        //将照片适配窗口
        QPixmap scalePixmap=pixmap.scaled(windowsSize,Qt::IgnoreAspectRatio,Qt::SmoothTransformation);
        //把图片写入窗口中
        QPalette palette=this->palette();
        palette.setBrush(QPalette::Background,QBrush(scalePixmap));
        //将调色盘运用到窗口
        this->setPalette(palette);
    }

    else if(state==1){
        //创建照片对象
        QPixmap pixmap(":/today.png");
        //获取窗口大小
        QSize windowsSize=this->size();
        //将照片适配窗口
        QPixmap scalePixmap=pixmap.scaled(windowsSize,Qt::IgnoreAspectRatio,Qt::SmoothTransformation);
        //把图片写入窗口中
        QPalette palette=this->palette();
        palette.setBrush(QPalette::Background,QBrush(scalePixmap));
        //将调色盘运用到窗口
        this->setPalette(palette);
    }
    else if(state==2){
        //创建照片对象
        QPixmap pixmap(":/background_today.jpg");
        //获取窗口大小
        QSize windowsSize=this->size();
        //将照片适配窗口
        QPixmap scalePixmap=pixmap.scaled(windowsSize,Qt::IgnoreAspectRatio,Qt::SmoothTransformation);
        //把图片写入窗口中
        QPalette palette=this->palette();
        palette.setBrush(QPalette::Background,QBrush(scalePixmap));
        //将调色盘运用到窗口
        this->setPalette(palette);
    }

}


void MainWindow::on_Today_Button_clicked()
{
     TodayPage= new today_page(nullptr);
     qDebug() << "Button clicked, creating today_page";
     TodayPage->show();
     this->hide();
}


void MainWindow::on_Yester_Button__clicked()
{
    PrevPage= new prev_page(nullptr);
    qDebug() << "Button clicked, creating prev_page";
    PrevPage->show();
    this->hide();
}


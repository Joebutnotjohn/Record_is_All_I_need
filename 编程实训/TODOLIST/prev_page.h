#ifndef PREV_PAGE_H
#define PREV_PAGE_H

#include <QWidget>
#include <QPainter>
#include<QPixmap>
#include<QPalette>
#include<QIcon>
#include<QLineEdit>

#include "mainwindow.h"

class MainWindow;  // 前向声明

namespace Ui {
class prev_page;
}

class prev_page : public QWidget
{
    Q_OBJECT

public:
    explicit prev_page(QWidget *parent = 0);
    void setBackGound(int num);
    ~prev_page();

private slots:
    void on_clearAllButton_clicked();
    void on_backButton_clicked();
    void on_weatherButton_clicked();
    void on_saveButton_clicked();

private:
    Ui::prev_page *ui;
    QLineEdit *customTextEdit;  // 添加文本框指针
    MainWindow *Mainwindow;
};

#endif // PREV_PAGE_H

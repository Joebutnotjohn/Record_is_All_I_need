#include "prev_page.h"
#include "ui_prev_page.h"
#include <QWidget>
#include <QPainter>
#include<QPixmap>
#include<QPalette>
#include<QIcon>

//点击日期进入日历的模块
#include <QDesktopServices>  // 用于打开网页
#include <QUrl>              // URL处理
#include<QLocale>           // 日期处理
#include<QDate>
#include<QDebug>

#include "mainwindow.h"

//保存文件的模块
#include <QFile>
#include <QTextStream>


prev_page::prev_page(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::prev_page)
{
    ui->setupUi(this);
    //设置todolist的名称
    this->setWindowTitle("Today's TODO List");
    //设置窗口大小
    this->resize(1920,1320);
    setBackGound(1);

    //点击日期的button处理
    // 1. 设置透明背景和样式（一次性设置）
    ui->DateButton->setStyleSheet(
        "background-color: transparent;"
        "font-family: 'Noto Serif', 'Noto Serif SC',serif;"
        "font-size: 70px;"
        "color: white;"
        "padding: 5px;"
    );

    // 2. 强制使用英文显示日期
    QLocale englishLocale(QLocale::English);
    ui->DateButton->setText(englishLocale.toString(QDate::currentDate(), "MMM.d"));

    // 3. 确保按钮不自动填充背景
    ui->DateButton->setAutoFillBackground(false);
        // 2. 连接按钮点击信号到槽函数
        connect(ui->DateButton, &QPushButton::clicked, this, []() {
            QUrl url("https://www.nongli.cn/");  // 替换为目标网址
            if (!url.isValid()) {
                qDebug() << "无效的URL！";
                return;
            }
            QDesktopServices::openUrl(url);  // 用默认浏览器打开
        });


        // 创建文本框
            customTextEdit = new QLineEdit(this);

            // 设置几何位置和大小（示例值，根据实际布局调整）

            customTextEdit->setGeometry(430,141,1381,1031);

            // 设置样式
            customTextEdit->setStyleSheet(
                "QLineEdit {"
                "   background-color: #f5ece4;"  // 浅粉色背景
                "   color: black;"               // 白色文字
                "   font-family: 宋体;"          // 宋体字体
                "   font-size: 20px;"            // 字体大小
                "   border: none;"  // 无边框
                "   border-radius: 5px;"         // 圆角
                "   padding: 5px 10px;"          // 内边距
                "}"
            );

            // 设置提示文字
            customTextEdit->setPlaceholderText("请输入内容...");
            customTextEdit->setAlignment(Qt::AlignLeft | Qt::AlignTop);

            //设置clearbutton的样式
            ui->clearAllButton->setStyleSheet("background-color:transparent");
            ui->clearAllButton->setIcon(QIcon(":/clearAll.png"));

            //设置backbutton的样式
            ui->backButton->setStyleSheet("background-color:transparent");
            ui->backButton->setIcon(QIcon(":/back.png"));

            //设置天气button的样式
            ui->weatherButton->setStyleSheet("background-color:transparent");
            ui->weatherButton->setIcon(QIcon(":/Weather Snow Shower Day.png"));

            //设置saveButton的样式
            ui->saveButton->setStyleSheet("background-color:transparent");
            ui->saveButton->setIcon(QIcon(":/save.png"));


}

prev_page::~prev_page()
{
    delete ui;
}

void prev_page::setBackGound(int state){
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
        QPixmap pixmap(":/prev_back.jpg");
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
        QPixmap pixmap(":/yesterday.png");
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

void prev_page::on_clearAllButton_clicked()
{
    customTextEdit->clear();
}

void prev_page::on_backButton_clicked()
{
    Mainwindow= new MainWindow(nullptr);
    qDebug() << "Button clicked, creating prev_page";
    Mainwindow->show();
    this->hide();
}

void prev_page::on_weatherButton_clicked()
{
    // 创建天气网URL对象
        QUrl weatherUrl("https://www.weather.com.cn/");

        // 验证URL有效性
        if (!weatherUrl.isValid()) {
            qWarning() << "无效的URL:" << weatherUrl;
            QMessageBox::warning(this, "错误", "天气网址无效");
            return;
        }

        // 使用系统默认浏览器打开
        if (!QDesktopServices::openUrl(weatherUrl)) {
            qWarning() << "无法打开浏览器";
            QMessageBox::warning(this, "错误", "无法启动浏览器");
        }
}

void prev_page::on_saveButton_clicked()
{
    QString text = customTextEdit->text();

        QFile file("D:\\code\\code\\Cplusplus\\TODOLIST\\MySummary.txt");
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);
            out << text;
            file.close();
            customTextEdit->setPlaceholderText("保存成功！");
        } else {
            customTextEdit->setPlaceholderText("保存失败！");
        }
        customTextEdit->clear();
}

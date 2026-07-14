#include "today_page.h"
#include "ui_today_page.h"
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

//添加日程，设置列表，保存文件的模块
#include <QFile>
#include <QDataStream>
#include <QCloseEvent>
#include <QMessageBox>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>

#include "mainwindow.h"


void today_page::setupListWidgets()
{
    // 设置列表属性
    ui->todoList->setSelectionMode(QAbstractItemView::NoSelection);
    ui->completionList->setSelectionMode(QAbstractItemView::NoSelection);

    // 设置两个列表的样式
    QString listStyle = "QListWidget { background-color:#e1eeeb; border-radius: 10px; padding: 5px;border: 1px solid rgba(200, 200, 200, 50); }"
                       "QListWidget::item { background-color: white; border-radius: 10px; height: 40px;margin: 4px; }";

    ui->todoList->setStyleSheet(listStyle);
    ui->completionList->setStyleSheet(listStyle);
}



//初始化ui界面 以及日期、天气等时尚小垃圾的icon添加、button美化
today_page::today_page(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::today_page)
{
    ui->setupUi(this);
    //设置todolist的名称
    this->setWindowTitle("Today's TODO List");
    //设置窗口大小
    this->resize(1920,1320);
    setBackGound(2);

    /*********************点击日期的button处理与美化*********************/
    // 1. 设置透明背景和样式（一次性设置）
    ui->DateButton->setStyleSheet(
        "background-color: transparent;"
        "font-family: 'Noto Serif', 'Noto Serif SC',serif;"
        "font-size: 70px;"
        "color: white;"
        "padding: 5px;"
    );

    // 2. 使用英文显示日期
    QLocale englishLocale(QLocale::English);
    ui->DateButton->setText(englishLocale.toString(QDate::currentDate(), "MMM.d"));

    // 3. 确保按钮不自动填充背景
    ui->DateButton->setAutoFillBackground(false);
    /****************************************************************/

    /************************输入框的设置,以及输入框的美化设计********************************/
    ui->inputBox->setPlaceholderText("输入待办事项...");
    ui->inputBox->setStyleSheet(
            "QLineEdit {"
            "   border: none;"
            "background-color:#e1eeeb;"
            "   border-radius: 8px;"
            "   padding: 5px;"
            "}"
     );
    /****************************************************************/
    //ui->inputBox->setStyleSheet("background-color:#c3dcd6");


    //list的美化
    setupListWidgets();

    /******************************设计各种时尚小垃圾的样式**********************************/
    //设置addbutton的样式
    ui->addButton->setIcon(QIcon(":/add (1).png"));
    ui->addButton->setStyleSheet("background-color:transparent");
        // 连接信号槽
        connect(ui->addButton, &QPushButton::clicked, this, &today_page::on_addButton_clicked);
        connect(ui->inputBox, &QLineEdit::returnPressed, this, &today_page::on_inputBox_returnPressed);
        loadTodosFromFile();

        //设置返回button的样式
        ui->backButton->setStyleSheet("background-color:transparent");
        ui->backButton->setIcon(QIcon(":/back.png"));

        //设置clear button的样式
        ui->clear_todo_Button->setStyleSheet("background-color:transparent");
        ui->clear_todo_Button->setIcon(QIcon(":/clear.png"));

        //设置clear_todo_Button_2的样式
        ui->clear_todo_Button_2->setStyleSheet("background-color:transparent");
        ui->clear_todo_Button_2->setIcon(QIcon(":/clear.png"));

        //设置clearAll的样式
        ui->clearAllButton->setStyleSheet("background-color:transparent");
        ui->clearAllButton->setIcon(QIcon(":/clearAll.png"));

        //设置天气button的样式
        ui->weatherButton->setStyleSheet("background-color:transparent");
        ui->weatherButton->setIcon(QIcon(":/Weather Snow Shower Day.png"));
    /***********************************************************************************/
}



today_page::~today_page()
{
    delete ui;
}


//背景图片的设置
void today_page::setBackGound(int state){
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
        QPixmap pixmap(":/back_today.jpg");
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




//动态创建水平布局，并对事项添加、删除的设计
QWidget* today_page::createTodoWidget(const QString &text, bool isCompleted)
{
    QWidget *widget = new QWidget();
    QHBoxLayout *layout = new QHBoxLayout(widget);
    layout->setContentsMargins(5, 5, 5, 5);

    // 完成按钮
    QPushButton *completeBtn = new QPushButton(isCompleted ? "" : "");
    completeBtn->setStyleSheet(
        "QPushButton {"
        "   border: none;"
        "}"
    );
    completeBtn->setIcon(QIcon(isCompleted ?":/rigth.png":":/circle.png"));
    // 设置固定图标尺寸（单位：像素）
    completeBtn->setIconSize(QSize(22, 22));
    connect(completeBtn, &QPushButton::clicked, this, &today_page::onCompleteButtonClicked);
    layout->addWidget(completeBtn);

    // 任务文本
    QLabel *label = new QLabel(text);
    label->setStyleSheet(
        "font-size: 25px;"
        "color: " + QString(isCompleted ? "#888" : "#000") + ";"
        + (isCompleted ? "text-decoration: line-through;" : "")
    );
    layout->addWidget(label, 1);

    // 删除按钮
    QPushButton *deleteBtn = new QPushButton("");
    deleteBtn->setStyleSheet(
        "QPushButton {"
        "   border: none;"
        "}"
    );
    deleteBtn->setIcon(QIcon(":/delete.png"));
    connect(deleteBtn, &QPushButton::clicked, this, &today_page::onDeleteButtonClicked);
    layout->addWidget(deleteBtn);

    // 保存引用
    widget->setProperty("completeBtn", QVariant::fromValue(completeBtn));
    widget->setProperty("label", QVariant::fromValue(label));

    return widget;
}

//如果isComplted为1，则说明已完成，则移动至completionlist并改变图标

void today_page::addTodoItem(const QString &text, bool isCompleted)
{
    if (text.isEmpty()) return;

    QListWidgetItem *item = new QListWidgetItem();
    item->setSizeHint(QSize(0, 40));

    QWidget *widget = createTodoWidget(text, isCompleted);

    if (isCompleted) {
        ui->completionList->addItem(item);
        ui->completionList->setItemWidget(item, widget);
    } else {
        ui->todoList->addItem(item);
        ui->todoList->setItemWidget(item, widget);
    }

    saveTodosToFile();
}


void today_page::moveToCompleted(QListWidgetItem *item)
{
    // 获取原widget
    QWidget *widget = ui->todoList->itemWidget(item);
    QString text = widget->property("label").value<QLabel*>()->text();

    // 从todoList移除
    ui->todoList->takeItem(ui->todoList->row(item));

    // 添加到completionList
    QListWidgetItem *newItem = new QListWidgetItem();
    newItem->setSizeHint(QSize(0, 40));
    QWidget *newWidget = createTodoWidget(text, true);
    ui->completionList->addItem(newItem);
    ui->completionList->setItemWidget(newItem, newWidget);
    saveTodosToFile();
}





void today_page::on_addButton_clicked()
{
    QString text = ui->inputBox->text().trimmed();
    if (!text.isEmpty()) {
        ui->inputBox->clear();  // 先清空输入框
        addTodoItem(text);      // 再添加项目
    }
}

void today_page::on_inputBox_returnPressed()
{
    on_addButton_clicked();
}


void today_page::onCompleteButtonClicked()
{

    QPushButton *button = qobject_cast<QPushButton*>(sender());
    if (!button) return;

    // 找到对应的item和label
    QWidget *widget = qobject_cast<QWidget*>(button->parent());
    QLabel *label = widget->findChild<QLabel*>(); // 假设文本是用QLabel显示的
    // 移动到已完成列表
    for (int i = 0; i < ui->todoList->count(); ++i) {
        if (ui->todoList->itemWidget(ui->todoList->item(i)) == widget) {
            moveToCompleted(ui->todoList->item(i));
            break;
        }
    }
    // 保存状态
    saveTodosToFile();
}


void today_page::onDeleteButtonClicked()
{
    QPushButton *button = qobject_cast<QPushButton*>(sender());
    if (!button) return;

    QWidget *widget = qobject_cast<QWidget*>(button->parent());

    // 检查在哪个列表中
    for (int i = 0; i < ui->todoList->count(); ++i) {
        if (ui->todoList->itemWidget(ui->todoList->item(i)) == widget) {
            delete ui->todoList->takeItem(i);
            saveTodosToFile();
            return;
        }
    }

    for (int i = 0; i < ui->completionList->count(); ++i) {
        if (ui->completionList->itemWidget(ui->completionList->item(i)) == widget) {
            delete ui->completionList->takeItem(i);
            saveTodosToFile();
            return;
        }
    }

}


//文档保存的功能函数
void today_page::loadTodosFromFile()
{
    QFile file(dataFilePath);
    if (!file.open(QIODevice::ReadOnly)) return;

    QDataStream in(&file);
    while (!in.atEnd()) {
        QString text;
        bool isCompleted;
        in >> text >> isCompleted;
        addTodoItem(text, isCompleted);
    }
    file.close();
}

void today_page::saveTodosToFile()
{
    QFile file(dataFilePath);
    if (!file.open(QIODevice::WriteOnly)) {
        QMessageBox::warning(this, "错误", "无法保存任务数据！");
        return;
    }

    QDataStream out(&file);

    // 保存未完成任务
    for (int i = 0; i < ui->todoList->count(); ++i) {
        QWidget *widget = ui->todoList->itemWidget(ui->todoList->item(i));
        QString text = widget->property("label").value<QLabel*>()->text();
        out << text << false;
    }

    // 保存已完成任务
    for (int i = 0; i < ui->completionList->count(); ++i) {
        QWidget *widget = ui->completionList->itemWidget(ui->completionList->item(i));
        QString text = widget->property("label").value<QLabel*>()->text();
        out << text << true;
    }

    file.close();
}


/******************************各种时尚小垃圾button对应的槽函数实现*********************************/

void today_page::on_backButton_clicked()
{
    Mainwindow= new MainWindow(nullptr);
    qDebug() << "Button clicked, creating prev_page";
    Mainwindow->show();
    this->hide();
}

void today_page::on_clear_todo_Button_clicked()
{
    // 确认对话框
        if (ui->todoList->count() )
        {
            ui->todoList->clear();  // 清空列表
            saveTodosToFile();      // 立即保存
        }
}

void today_page::on_clear_todo_Button_2_clicked()
{
    // 确认对话框
        if (ui->completionList->count() )
        {
            ui->completionList->clear();  // 清空列表
            saveTodosToFile();      // 立即保存
        }
}

void today_page::on_clearAllButton_clicked()
{
    if (ui->todoList->count() )
    {
        ui->todoList->clear();  // 清空列表
        saveTodosToFile();      // 立即保存
    }
    // 确认对话框
        if (ui->completionList->count() )
        {
            ui->completionList->clear();  // 清空列表
            saveTodosToFile();      // 立即保存
        }
}

void today_page::on_weatherButton_clicked()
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

void today_page::on_DateButton_clicked()
{
    QUrl url("https://www.nongli.cn/");  // 替换为目标网址
    if (!url.isValid()) {
        qDebug() << "无效的URL！";
        return;
    }
    QDesktopServices::openUrl(url);  // 用默认浏览器打开
}


void today_page::closeEvent(QCloseEvent *event) {
    saveTodosToFile();
    event->accept();
}

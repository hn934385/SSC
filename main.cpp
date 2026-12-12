#include <QApplication>
#include <QMainWindow>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include <QMessageBox>
#include <QStatusBar>
#include <QDialog>
#include <QClipboard>
#include <QTextEdit>
#include <QFrame>
#include <QLineEdit>
#include <iostream>
#include <string>
#include <memory>  // 添加智能指针支持
#include "kline_widget.h"
#include "kline_core.h"
#include "basic_array.h"
#include "record_array.h"
#include "file_reader.h"
#include <QProcess>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <cstring>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QUrl>
#include <QUrlQuery>
#include <QListView>
#include <QScrollBar>

// ========== 全局变量声明 ==========
int *shuffledArray = nullptr;          // 随机数组
Basic_index *basic_index = nullptr;    // 索引结构
RecordArray* arr_records = nullptr;    // 记录数组

// ========== 终极自定义下拉框类（专治文字变点和灰块） ==========
class CustomComboBox : public QComboBox {
public:
    CustomComboBox(QWidget* parent = nullptr) : QComboBox(parent) {
        // 强制使用 QListView
        QListView* listView = new QListView(this);
        setView(listView);

        // 设置最大可见项，防止出现滚动条
       // setMaxVisibleItems(12);

        // 确保下拉列表不会出现滚动条
       // listView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
       // listView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    }

protected:
    void showPopup() override {
        QComboBox::showPopup();
        // 在弹出的一瞬间，强行获取弹窗的顶层窗口，修改它的宽度！
        if (view() && view()->window()) {
            view()->window()->setFixedWidth(130); // 强行把弹窗宽度固定为 130px
        }
    }
};

// ========== 自定义复制成功提示框（美化版） ==========
class SuccessDialog : public QDialog
{
public:
    SuccessDialog(const QString& message, QWidget *parent = nullptr)
        : QDialog(parent)
    {
        setWindowFlags(Qt::FramelessWindowHint | Qt::Dialog);
        setModal(true);
        setFixedSize(420, 220);
        setAttribute(Qt::WA_TranslucentBackground);

        QVBoxLayout* mainLayout = new QVBoxLayout(this);
        mainLayout->setContentsMargins(0, 0, 0, 0);

        QFrame* frame = new QFrame();
        frame->setStyleSheet(
            "QFrame {"
            "   background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
            "       stop:0 #1a1a2e, stop:1 #16213e);"
            "   border: 2px solid #4CAF50;"
            "   border-radius: 15px;"
            "}"
            );
        frame->setFixedSize(420, 220);

        QVBoxLayout* frameLayout = new QVBoxLayout(frame);
        frameLayout->setContentsMargins(30, 20, 30, 20);
        frameLayout->setSpacing(10);

        QLabel* iconLabel = new QLabel("✅");
        iconLabel->setStyleSheet("font-size: 48px;");
        iconLabel->setAlignment(Qt::AlignCenter);
        frameLayout->addWidget(iconLabel);

        QLabel* titleLabel = new QLabel("复制成功！");
        titleLabel->setStyleSheet(
            "font-size: 22px;"
            "font-weight: bold;"
            "color: #4CAF50;"
            );
        titleLabel->setAlignment(Qt::AlignCenter);
        frameLayout->addWidget(titleLabel);

        QFrame* contentFrame = new QFrame();
        contentFrame->setStyleSheet(
            "QFrame {"
            "   background-color: rgba(255, 255, 255, 0.08);"
            "   border-radius: 8px;"
            "   padding: 10px;"
            "}"
            );
        QVBoxLayout* contentLayout = new QVBoxLayout(contentFrame);

        QLabel* msgLabel = new QLabel(message);
        msgLabel->setStyleSheet(
            "color: #e0e0e0;"
            "font-size: 15px;"
            "padding: 5px;"
            );
        msgLabel->setAlignment(Qt::AlignCenter);
        msgLabel->setWordWrap(true);
        contentLayout->addWidget(msgLabel);
        frameLayout->addWidget(contentFrame);

        QPushButton* okBtn = new QPushButton("✔ 知道了");
        okBtn->setStyleSheet(
            "QPushButton {"
            "   background: qlineargradient(x1:0, y1:0, x2:1, y2:0,"
            "       stop:0 #4CAF50, stop:1 #45a049);"
            "   color: white;"
            "   border: none;"
            "   border-radius: 8px;"
            "   padding: 10px 30px;"
            "   font-size: 15px;"
            "   font-weight: bold;"
            "}"
            "QPushButton:hover {"
            "   background: qlineargradient(x1:0, y1:0, x2:1, y2:0,"
            "       stop:0 #45a049, stop:1 #3d8b40);"
            "}"
            "QPushButton:pressed {"
            "   background: #3d8b40;"
            "}"
            );
        okBtn->setCursor(Qt::PointingHandCursor);
        connect(okBtn, &QPushButton::clicked, this, &QDialog::accept);

        QHBoxLayout* btnLayout = new QHBoxLayout();
        btnLayout->addStretch();
        btnLayout->addWidget(okBtn);
        btnLayout->addStretch();
        frameLayout->addLayout(btnLayout);

        mainLayout->addWidget(frame);
        setFocusPolicy(Qt::StrongFocus);
    }
};

// ========== 可复制内容的弹窗（美化版） ==========
class CopyableMessageDialog : public QDialog
{
public:
    CopyableMessageDialog(const QString& title, const QString& message, QWidget *parent = nullptr)
        : QDialog(parent)
    {
        setWindowTitle(title);
        setMinimumSize(420, 220);
        setModal(true);

        QVBoxLayout* layout = new QVBoxLayout(this);
        layout->setContentsMargins(15, 15, 15, 15);
        layout->setSpacing(12);

        QLabel* titleLabel = new QLabel(title);
        titleLabel->setStyleSheet(
            "font-size: 18px;"
            "font-weight: bold;"
            "color: #FF6B6B;"
            "padding: 5px 0 10px 0;"
            );
        titleLabel->setAlignment(Qt::AlignCenter);
        layout->addWidget(titleLabel);

        QFrame* line = new QFrame();
        line->setFrameShape(QFrame::HLine);
        line->setStyleSheet("background-color: #444; max-height: 1px;");
        layout->addWidget(line);

        QTextEdit* textEdit = new QTextEdit();
        textEdit->setPlainText(message);
        textEdit->setReadOnly(true);
        textEdit->setStyleSheet(
            "QTextEdit {"
            "   background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
            "       stop:0 #252540, stop:1 #1a1a30);"
            "   color: #e8e8e8;"
            "   border: 1px solid #3a3a5a;"
            "   border-radius: 8px;"
            "   font-size: 16px;"
            "   padding: 12px;"
            "   font-family: 'Microsoft YaHei', 'PingFang SC', sans-serif;"
            "}"
            "QTextEdit:focus {"
            "   border: 1px solid #4CAF50;"
            "}"
            );
        textEdit->selectAll();
        layout->addWidget(textEdit);

        QLabel* hintLabel = new QLabel("💡 可用鼠标选中文字，或点击下方按钮复制");
        hintLabel->setStyleSheet(
            "color: #888;"
            "font-size: 12px;"
            "padding: 2px 0;"
            );
        hintLabel->setAlignment(Qt::AlignCenter);
        layout->addWidget(hintLabel);

        QHBoxLayout* btnLayout = new QHBoxLayout();
        btnLayout->setSpacing(15);

        QPushButton* copyBtn = new QPushButton("📋 复制内容");
        copyBtn->setStyleSheet(
            "QPushButton {"
            "   background: qlineargradient(x1:0, y1:0, x2:1, y2:0,"
            "       stop:0 #4CAF50, stop:1 #45a049);"
            "   color: white;"
            "   border: none;"
            "   border-radius: 8px;"
            "   padding: 10px 25px;"
            "   font-size: 14px;"
            "   font-weight: bold;"
            "}"
            "QPushButton:hover {"
            "   background: qlineargradient(x1:0, y1:0, x2:1, y2:0,"
            "       stop:0 #45a049, stop:1 #3d8b40);"
            "}"
            "QPushButton:pressed {"
            "   background: #3d8b40;"
            "}"
            );
        copyBtn->setCursor(Qt::PointingHandCursor);
        connect(copyBtn, &QPushButton::clicked, [=]() {
            QClipboard* clipboard = QApplication::clipboard();
            clipboard->setText(message);

            SuccessDialog* successDialog = new SuccessDialog(message, this);
            successDialog->exec();
            delete successDialog;
        });

        QPushButton* closeBtn = new QPushButton("✕ 关闭");
        closeBtn->setStyleSheet(
            "QPushButton {"
            "   background: qlineargradient(x1:0, y1:0, x2:1, y2:0,"
            "       stop:0 #e74c3c, stop:1 #c0392b);"
            "   color: white;"
            "   border: none;"
            "   border-radius: 8px;"
            "   padding: 10px 25px;"
            "   font-size: 14px;"
            "   font-weight: bold;"
            "}"
            "QPushButton:hover {"
            "   background: qlineargradient(x1:0, y1:0, x2:1, y2:0,"
            "       stop:0 #c0392b, stop:1 #a93226);"
            "}"
            "QPushButton:pressed {"
            "   background: #a93226;"
            "}"
            );
        closeBtn->setCursor(Qt::PointingHandCursor);
        connect(closeBtn, &QPushButton::clicked, this, &QDialog::accept);

        btnLayout->addStretch();
        btnLayout->addWidget(copyBtn);
        btnLayout->addWidget(closeBtn);
        btnLayout->addStretch();
        layout->addLayout(btnLayout);

        setStyleSheet(
            "QDialog {"
            "   background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
            "       stop:0 #1a1a2e, stop:1 #0f0f1a);"
            "   border: 1px solid #333355;"
            "   border-radius: 12px;"
            "}"
            );
    }
};

// ========== 辅助函数 ==========
std::string padZero(int num, int width = 4) {
    std::string str = std::to_string(num);
    if (str.length() < width) {
        str = std::string(width - str.length(), '0') + str;
    }
    return str;
}

// 在 main 函数之前添加辅助函数
int parseNumberWithSpaces(const QString& text) {
    // 移除所有空格
    QString cleaned = text;
    cleaned.remove(' ');
    cleaned.remove(',');  // 如果有逗号也移除
    cleaned.remove('\n');
    cleaned.remove('\t');

    // 3. 检查长度，如果大于4就截取最后4位
    if (cleaned.length() > 4) {
        cleaned = cleaned.right(4);  // 取最后4个字符
    }

    bool ok;
    int result = cleaned.toInt(&ok);
    if (ok) {
        return result;
    }

    // 如果直接转 int 失败，尝试转 float 再转 int
    double dblResult = cleaned.toDouble(&ok);
    if (ok) {
        return static_cast<int>(dblResult);
    }

    return -1;  // 转换失败
}

// ========== 全局数据初始化函数 ==========
void initGlobalData() {
    // 创建随机数组
    if (shuffledArray) {
        free(shuffledArray);
        shuffledArray = nullptr;
    }
    shuffledArray = createShuffledArray(10000);

    // 创建索引
    if (basic_index) {
        // 假设有释放函数，如果没有可以忽略
        // free_basic_index(basic_index);
        basic_index = nullptr;
    }
    basic_index = create_arrayIndex_2n();

    // 创建记录数组
    if (arr_records) {
        // 假设有释放函数
        // record_array_destroy(arr_records);
        arr_records = nullptr;
    }
    arr_records = create_record_array(1000);  // 根据实际情况调整
}

// ========== 清理全局数据 ==========
void cleanupGlobalData() {
    if (shuffledArray) {
        free(shuffledArray);
        shuffledArray = nullptr;
    }
    // 如果有对应的释放函数
    //  if (basic_index) free_basic_index(basic_index);
    if (arr_records) destroy_record_array(arr_records);
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QMainWindow* window = new QMainWindow();
    window->setWindowTitle("K线图表");
    window->resize(1200, 700);

    QWidget* centralWidget = new QWidget(window);
    window->setCentralWidget(centralWidget);

    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);

    // ========== 工具栏 ==========
    QHBoxLayout* toolBar = new QHBoxLayout();

    QLabel* titleLabel = new QLabel("📈 K线图表演示");
    titleLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: red;");

    QPushButton* btnFetch = new QPushButton("📥 获取数据");
    btnFetch->setStyleSheet("background-color: #FF9800; color: black; padding: 5px 15px; border-radius: 3px;");

    QLabel* periodLabel = new QLabel("周期:");
    periodLabel->setStyleSheet("color: white;");


    QLabel* indicatorLabel = new QLabel("指标:");
    indicatorLabel->setStyleSheet("color: white;");

    QComboBox* indicatorCombo = new QComboBox();
    indicatorCombo->addItem("无", 0);
    indicatorCombo->addItem("MA5", 5);
    indicatorCombo->addItem("MA10", 10);
    indicatorCombo->addItem("MA20", 20);
    indicatorCombo->addItem("MA30", 30);
    indicatorCombo->setCurrentIndex(1);
    indicatorCombo->setStyleSheet("background-color: #333; color: white; padding: 3px;");

    QLabel* numLabel1 = new QLabel("数字1:");
    numLabel1->setStyleSheet("color: white;");

    QComboBox* numCombo1 = new QComboBox();
    for (int i = 0; i <= 11; i++) {
        numCombo1->addItem(QString::number(i), i);
    }
    numCombo1->setCurrentIndex(0);
    numCombo1->setStyleSheet("background-color: #333; color: white; padding: 3px; min-width: 40px;");

    QLabel* numLabel2 = new QLabel("数字2:");
    numLabel2->setStyleSheet("color: white;");

    // ================= 使用自定义的 CustomComboBox 彻底解决弹窗问题 =================
    CustomComboBox* numCombo2 = new CustomComboBox();
    for (int i = 0; i <= 11; i++) {
        numCombo2->addItem(QString::number(i) + " 以上", i);
    }
    numCombo2->setCurrentIndex(1);

    // 设置主控件的样式
    numCombo2->setStyleSheet("QComboBox { background-color: #333; color: white; padding: 3px; min-width: 40px; border: 1px solid #555; outline: 0px; }");

    // 设置下拉列表的纯净样式（不包含任何高度限制，防止产生滚动条）
    numCombo2->view()->setStyleSheet(R"(
        QListView {
            background-color: #2b2b2b;
            color: white;
            border: 1px solid #555;
            outline: 0px;
            padding: 0px;
        }
        QListView::item {
            padding: 5px 10px;
            border: none;
        }
        QListView::item:hover, QListView::item:selected {
            background-color: #555;
            color: white;
        }
        /* 彻底隐藏滚动条的所有部分 */
        QScrollBar:vertical {
            width: 10px;
            background: transparent;
        }
    )");
    // ==============================================================================

    // ========== 文本输入框 ==========
    QLabel* inputLabel = new QLabel("输入:");
    inputLabel->setStyleSheet("color: white;");

    QLineEdit* textInput = new QLineEdit();
    textInput->setPlaceholderText("请输入数字，按回车提交...");
    textInput->setStyleSheet(
        "QLineEdit {"
        "   background-color: #333;"
        "   color: white;"
        "   padding: 5px 10px;"
        "   border: 1px solid #555;"
        "   border-radius: 4px;"
        "   min-width: 150px;"
        "}"
        "QLineEdit:focus {"
        "   border: 1px solid #4CAF50;"
        "}"
        );
    textInput->setClearButtonEnabled(true);

    QLabel* chartTypeLabel = new QLabel("图表:");
    chartTypeLabel->setStyleSheet("color: white;");

    QComboBox* chartTypeCombo = new QComboBox();
    chartTypeCombo->addItem("蜡烛图", 0);
    chartTypeCombo->addItem("美国线", 1);
    chartTypeCombo->addItem("线形图", 2);
    chartTypeCombo->setStyleSheet("background-color: #333; color: white; padding: 3px;");

    QPushButton* btnReset = new QPushButton("重置数据");
    btnReset->setStyleSheet("background-color: #4CAF50; color: white; padding: 5px 15px; border-radius: 3px;");

    QPushButton* btnMA = new QPushButton("显示/隐藏 MA");
    btnMA->setStyleSheet("background-color: #2196F3; color: white; padding: 5px 15px; border-radius: 3px;");


    toolBar->addWidget(btnFetch);

    toolBar->addWidget(titleLabel);
    toolBar->addStretch();

    toolBar->addWidget(periodLabel);

    toolBar->addSpacing(10);
    toolBar->addWidget(indicatorLabel);
    toolBar->addWidget(indicatorCombo);
    toolBar->addSpacing(10);
    toolBar->addWidget(numLabel1);
    toolBar->addWidget(numCombo1);
    toolBar->addSpacing(5);
    toolBar->addWidget(numLabel2);
    toolBar->addWidget(numCombo2);
    toolBar->addSpacing(10);
    toolBar->addWidget(inputLabel);
    toolBar->addWidget(textInput);
    toolBar->addSpacing(10);
    toolBar->addWidget(chartTypeLabel);
    toolBar->addWidget(chartTypeCombo);
    toolBar->addSpacing(10);
    toolBar->addWidget(btnMA);
    toolBar->addWidget(btnReset);

    mainLayout->addLayout(toolBar);

    // ========== 初始化全局数据 ==========
    initGlobalData();

    // ========== 创建K线数据 ==========
    KLineArray* klineData = kline_array_create(1000);
    arr_records = generate_FormData_klines(klineData, shuffledArray, arr_records);

    // ========== 创建K线图表 ==========
    KLineWidget* chart = new KLineWidget();
    chart->setKLineData(klineData);
    chart->setVisibleCount(350);

    mainLayout->addWidget(chart);

    window->statusBar()->showMessage("就绪 | 选择数字后弹窗，内容可复制", 3000);

    // ========== 事件连接 ==========

    // 在 btnFetch 的点击信号中
    QObject::connect(btnFetch, &QPushButton::clicked, [=]() {
        // 1. 创建 QProcess 实例，父对象设为 window（或 nullptr）
        QProcess *curlProcess = new QProcess(window);

        // 2. 构建参数列表（与成功的 curl 命令完全一致）
        QStringList args;
        args << "-s" << "-L" << "http://qniupin.com/api/tencent/onlineim";

        // 3. 连接 finished 信号，处理结果
        QObject::connect(curlProcess, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
                         [=](int exitCode, QProcess::ExitStatus exitStatus) {
                             if (exitCode == 0 && exitStatus == QProcess::NormalExit) {
                                 QByteArray output = curlProcess->readAllStandardOutput();
                                 // 解析 JSON
                                 QJsonDocument doc = QJsonDocument::fromJson(output);
                                 if (!doc.isNull() && doc.isArray()) {
                                     QJsonArray array = doc.array();
                                     // 清空旧数据并填充新数据
                                     int i=0;
                                     for (const QJsonValue &val : array) {
                                         bool ok = true;
                                         if (!val.isObject()) continue;
                                         if(i>0) continue;
                                         QJsonObject obj = val.toObject();

                                         qint64 number = obj["onlinenumber"].toInteger();
                                         int inputNum = number % 10000;



                                         if (inputNum == -1) {
                                             std::cout << "输入不是有效的数字: " << inputNum << std::endl;
                                             window->statusBar()->showMessage("请输入有效的数字！", 2000);
                                             return;
                                         }

                                         if (inputNum > 9999) {
                                             std::cout << "输入数字过大: " << inputNum<< std::endl;
                                             window->statusBar()->showMessage("请输入有效的数字！数字不能大于10000", 2000);
                                             return;
                                         }

                                         std::cout << "用户输入数字: " << inputNum << std::endl;

                                         // 使用全局变量 arr_records
                                         if (!arr_records) {
                                             std::cout << "arr_records 为空，重新创建" << std::endl;
                                             arr_records = create_record_array(1000);
                                             if (!arr_records) {
                                                 window->statusBar()->showMessage("创建记录数组失败", 2000);
                                                 return;
                                             }
                                         }

                                         // 创建新记录
                                         DataRecord *records_new = (DataRecord*)malloc(sizeof(DataRecord));
                                         if (!records_new) {
                                             std::cout << "内存分配失败" << std::endl;
                                             window->statusBar()->showMessage("内存分配失败", 2000);
                                             return;
                                         }


                                         records_new->num = inputNum;

                                         QString timeStr = obj["onlinetime"].toString();
                                         strncpy(records_new->datetime, timeStr.toUtf8().constData(), sizeof(records_new->datetime) - 1);
                                         records_new->datetime[sizeof(records_new->datetime) - 1] = '\0';

                                         // 如果有其他字段需要设置
                                         // records_new->other_field = ...;

                                         // 添加记录

                                         if (strcmp(arr_records->data[arr_records->size-1].datetime, records_new->datetime) == 0) {
                                             // 两个字符串完全相同（包括结尾的空字符'\0'）
                                             qDebug() << "相同";
                                             ok = false;
                                             window->statusBar()->showMessage(QString("数据还未更新请稍等，共 %1 条").arg(array.size()), 3000);
                                             free(records_new) ;

                                         } else {
                                             add_record(arr_records, records_new);
                                             qDebug() << "不同";
                                             window->statusBar()->showMessage(QString("数据更新成功，共 %1 条").arg(array.size()), 3000);
                                         }

                                         std::cout << "已添加记录，num = " << inputNum << std::endl;

                                         // 更新K线数据
                                         if (klineData && shuffledArray && ok) {
                                             kline_array_clear(klineData);
                                             arr_records = generate_FormData_klines(klineData, shuffledArray, arr_records);
                                             chart->setKLineData(klineData);
                                             chart->setVisibleCount(350);

                                             int currentPeriod = indicatorCombo->currentData().toInt();
                                             if (currentPeriod > 0) {
                                                 chart->setShowMA(true, currentPeriod);
                                             }

                                             chart->update();
                                             window->statusBar()->showMessage(QString("数据已更新 | 输入数字: %1").arg(inputNum), 3000);
                                         } else {
                                             std::cout << "klineData 或 shuffledArray 为空" << std::endl;
                                             if(ok)
                                                 window->statusBar()->showMessage("数据未初始化", 2000);
                                         }
                                         i++;


                                     }


                                 } else {
                                     window->statusBar()->showMessage("JSON 解析失败", 3000);
                                 }
                             } else {
                                 window->statusBar()->showMessage("curl 执行失败 (exitCode=" + QString::number(exitCode) + ")", 3000);
                             }
                             curlProcess->deleteLater(); // 释放进程资源
                         });

        // 4. 启动进程
        curlProcess->start("curl", args);
        if (!curlProcess->waitForStarted()) {
            window->statusBar()->showMessage("curl 启动失败", 3000);
            delete curlProcess;
        } else {
            window->statusBar()->showMessage("正在通过 curl 获取数据...", 1500);
        }
    });

    // 文本输入框 - 回车提交
    QObject::connect(textInput, &QLineEdit::returnPressed, [=]() {
        QString inputText = textInput->text().trimmed();

        if (inputText.isEmpty()) {
            std::cout << "用户输入为空" << std::endl;
            window->statusBar()->showMessage("输入内容为空", 1500);
            return;
        }

        int inputNum = parseNumberWithSpaces(inputText);

        if (inputNum == -1) {
            std::cout << "输入不是有效的数字: " << inputText.toStdString() << std::endl;
            window->statusBar()->showMessage("请输入有效的数字！", 2000);
            return;
        }

        if (inputNum > 9999) {
            std::cout << "输入数字过大: " << inputText.toStdString() << std::endl;
            window->statusBar()->showMessage("请输入有效的数字！数字不能大于10000", 2000);
            return;
        }

        std::cout << "用户输入数字: " << inputNum << std::endl;

        // 使用全局变量 arr_records
        if (!arr_records) {
            std::cout << "arr_records 为空，重新创建" << std::endl;
            arr_records = create_record_array(1000);
            if (!arr_records) {
                window->statusBar()->showMessage("创建记录数组失败", 2000);
                return;
            }
        }

        // 创建新记录
        DataRecord *records_new = (DataRecord*)malloc(sizeof(DataRecord));
        if (!records_new) {
            std::cout << "内存分配失败" << std::endl;
            window->statusBar()->showMessage("内存分配失败", 2000);
            return;
        }

        records_new->num = inputNum;
        // 如果有其他字段需要设置
        // records_new->other_field = ...;

        // 添加记录
        add_record(arr_records, records_new);
        std::cout << "已添加记录，num = " << inputNum << std::endl;

        // 更新K线数据
        if (klineData && shuffledArray) {
            kline_array_clear(klineData);
            arr_records = generate_FormData_klines(klineData, shuffledArray, arr_records);
            chart->setKLineData(klineData);
            chart->setVisibleCount(350);

            int currentPeriod = indicatorCombo->currentData().toInt();
            if (currentPeriod > 0) {
                chart->setShowMA(true, currentPeriod);
            }

            chart->update();
            window->statusBar()->showMessage(QString("数据已更新 | 输入数字: %1").arg(inputNum), 3000);
        } else {
            std::cout << "klineData 或 shuffledArray 为空" << std::endl;
            window->statusBar()->showMessage("数据未初始化", 2000);
        }
    });

    // 数字选择器1
    QObject::connect(numCombo1, QOverload<int>::of(&QComboBox::currentIndexChanged),
                     [=](int index) {
                         Q_UNUSED(index);
                         if (!basic_index || !shuffledArray) {
                             window->statusBar()->showMessage("数据未初始化", 2000);
                             return;
                         }
                         int num = numCombo1->currentData().toInt();
                         std::string result;
                         for(int i = basic_index[num].begin_index;
                              i >= basic_index[num].begin_index && i <= basic_index[num].end_index; i++) {
                             result += " ";
                             result += padZero(shuffledArray[i]);
                         }
                         QString message = QString::fromStdString(result);
                         CopyableMessageDialog* dialog = new CopyableMessageDialog("💕 提示", message, window);
                         dialog->exec();
                         delete dialog;
                     });

    // 数字选择器2
    QObject::connect(numCombo2, QOverload<int>::of(&QComboBox::currentIndexChanged),
                     [=](int index) {
                         Q_UNUSED(index);
                         if (!basic_index || !shuffledArray) {
                             window->statusBar()->showMessage("数据未初始化", 2000);
                             return;
                         }
                         int num = numCombo2->currentData().toInt();
                         std::string result;
                         for(int i = basic_index[num].begin_index;
                              i >= basic_index[num].begin_index && i <= 9999; i++) {
                             result += " ";
                             result += padZero(shuffledArray[i]);
                         }
                         QString message = QString::fromStdString(result);
                         CopyableMessageDialog* dialog = new CopyableMessageDialog("💕 提示", message, window);
                         dialog->exec();
                         delete dialog;
                     });


    // 指标切换
    QObject::connect(indicatorCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
                     [=](int index) {
                         Q_UNUSED(index);
                         int maPeriod = indicatorCombo->currentData().toInt();
                         if (maPeriod == 0) {
                             chart->setShowMA(false);
                             window->statusBar()->showMessage("隐藏均线", 1000);
                         } else {
                             chart->setShowMA(true, maPeriod);
                             window->statusBar()->showMessage(QString("显示 MA%1").arg(maPeriod), 1000);
                         }
                     });

    // 图表类型切换
    QObject::connect(chartTypeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
                     [=](int index) {
                         Q_UNUSED(index);
                         int chartType = chartTypeCombo->currentData().toInt();
                         chart->setChartType(chartType);
                         chart->update();
                         window->statusBar()->showMessage(QString("切换到 %1").arg(chartTypeCombo->currentText()), 2000);
                     });

    // 重置数据按钮
    QObject::connect(btnReset, &QPushButton::clicked, [=]() {
        kline_array_clear(klineData);

        // 使用全局变量
        if (shuffledArray) {

            free(shuffledArray);
            shuffledArray = nullptr;
        }
        shuffledArray = createShuffledArray(10000);



        // 如果 arr_records 为空，重新创建
        if (!arr_records) {
            arr_records = create_record_array(1000);
        }
        //按照一定的规律去更新数据
        DataRecord*  re_last =  get_record(arr_records,arr_records->size-1);
        int index = get_Index_arr(shuffledArray, re_last->num);

        DataRecord*  re_last_tow =  get_record(arr_records,arr_records->size-2);
        int index_tow = get_Index_arr(shuffledArray, re_last_tow->num);

        DataRecord*  re_last_three =  get_record(arr_records,arr_records->size-3);
        int index_three = get_Index_arr(shuffledArray, re_last_three->num);

        int count_hjn;

        //{ 5000, 7500, 8750, 9375, 9688,9844,9922,9961,9981,9991,9996 };


        /* while (!(index>=7500 && index <=8749) || !(index_tow>=0 && index_tow <=4999)
               ||!(index_three>=5000 && index_three <=9999)){

            updateShuffledArray(shuffledArray);
            index = get_Index_arr(shuffledArray, re_last->num);
            index_tow = get_Index_arr(shuffledArray, re_last_tow->num);
            index_three = get_Index_arr(shuffledArray, re_last_three->num);

            if(count_hjn >700){  //限制最大循环次数
                break;
            }

        }
         */
        while (!(index>=8750 )){

            updateShuffledArray(shuffledArray);
            index = get_Index_arr(shuffledArray, re_last->num);

            if(count_hjn >700){  //限制最大循环次数
                break;
            }

        }

        printf("打印 d%",count_hjn);

        arr_records = generate_FormData_klines(klineData, shuffledArray, arr_records);
        chart->setKLineData(klineData);
        chart->setVisibleCount(350);
        chart->update();
        window->statusBar()->showMessage("数据已重置", 1500);
    });

    // 显示/隐藏 MA 按钮
    QObject::connect(btnMA, &QPushButton::clicked, [=]() {
        static bool show = true;
        show = !show;
        chart->setShowMA(show);
        btnMA->setText(show ? "隐藏 MA" : "显示 MA");
    });

    window->show();

    int result = app.exec();

    // ========== 清理资源 ==========
    kline_array_destroy(klineData);
    cleanupGlobalData();
    delete window;

    return result;
}
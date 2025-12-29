#include "WaitDialog.h"
#include <QApplication>

WaitDialog::WaitDialog(QWidget* parent) : QDialog(parent) {
    // 设置对话框属性
    setWindowFlags(Qt::Dialog | Qt::CustomizeWindowHint | Qt::WindowTitleHint);
    setWindowTitle(QString("加载中"));
    setModal(true);
    setFixedSize(300, 100);
    
    // 创建布局
    auto* layout = new QVBoxLayout(this);
    layout->setSpacing(10);
    layout->setContentsMargins(20, 20, 20, 20);
    
    // 创建消息标签
    _messageLabel = new QLabel(QString("正在加载模型，请稍候..."), this);
    _messageLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(_messageLabel);
    
    // 创建进度条
    _progressBar = new QProgressBar(this);
    _progressBar->setRange(0, 100);
    _progressBar->setValue(0);
    _progressBar->setTextVisible(true);
    layout->addWidget(_progressBar);
}

WaitDialog::~WaitDialog() {
}

void WaitDialog::setMessage(const QString& message) {
    if (_messageLabel) {
        _messageLabel->setText(message);
    }
}

void WaitDialog::setProgress(int value) {
    if (_progressBar) {
        _progressBar->setValue(value);
    }
}

void WaitDialog::updateProgress(const QString& message, int value) {
    setMessage(message);
    setProgress(value);
    // 处理事件以更新UI
    QApplication::processEvents();
}

void WaitDialog::closeDialog() {
    accept();
}

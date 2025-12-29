#pragma once

#include <QDialog>
#include <QLabel>
#include <QProgressBar>
#include <QVBoxLayout>
#include <QTimer>

// 等待对话框 - 用于显示加载进度
class WaitDialog : public QDialog {
    Q_OBJECT
public:
    explicit WaitDialog(QWidget* parent = nullptr);
    ~WaitDialog() override;

    // 设置提示文本
    void setMessage(const QString& message);
    
    // 设置进度值 (0-100)
    void setProgress(int value);
    
    // 更新消息和进度
    void updateProgress(const QString& message, int value);

public slots:
    // 关闭对话框
    void closeDialog();

private:
    QLabel* _messageLabel = nullptr;
    QProgressBar* _progressBar = nullptr;
};

#include "MainWindow.h"
#include "OSGWidget.h"
#include "WaitDialog.h"
#include <QApplication>
#include <QMenuBar>
#include <QFileDialog>
#include <QStatusBar>
#include <QTimer>
#include <QMessageBox>
#include <QFileInfo>
#include <QDebug>
#include <functional>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    auto* w = new OSGWidget(this);
    setCentralWidget(w);
    resize(1024, 768);

    _statsLabel = new QLabel(this);
    statusBar()->addPermanentWidget(_statsLabel, 1);
    connect(w, &OSGWidget::statsUpdated, this, [this](double fps, double memMB) {
        _statsLabel->setText(QString("帧率: %1  内存: %2 MB").arg(fps, 0, 'f', 1).arg(memMB, 0, 'f', 1));
    });

    _treeDock = new QDockWidget(QString("模型结构"), this);
    _treeView = new QTreeView(_treeDock);
    _treeModel = new QStandardItemModel(_treeView);
    _treeModel->setHorizontalHeaderLabels(QStringList() << QString("节点"));
    _treeView->setModel(_treeModel);
    _treeDock->setWidget(_treeView);
    addDockWidget(Qt::LeftDockWidgetArea, _treeDock);

    _propDock = new QDockWidget(QString("属性"), this);
    _propView = new QTextEdit(_propDock);
    _propView->setReadOnly(true);
    _propDock->setWidget(_propView);
    addDockWidget(Qt::RightDockWidgetArea, _propDock);

    connect(w, &OSGWidget::propertiesUpdated, this, [this](const QString& text){
        _propView->setPlainText(text);
    });

    auto* fileMenu = menuBar()->addMenu(QString("文件"));
    auto* openAct = fileMenu->addAction(QString("打开..."));
    connect(openAct, &QAction::triggered, this, [this]() {
        // 从设置中读取上次打开的目录
        QString lastDir = _settings.value("lastOpenDir", QString()).toString();
        QString filters = QString("3D 模型文件 (*.osg *.osgt *.ive *.obj *.gltf *.glb *.lmb);;所有文件 (*.*)");
        QString path = QFileDialog::getOpenFileName(this, QString("打开模型"), lastDir, filters);
        if (path.isEmpty()) return;
        
        // 保存当前目录
        _settings.setValue("lastOpenDir", QFileInfo(path).absolutePath());
        
        try {
            // 创建并显示等待对话框（堆上创建，避免生命周期问题）
            auto* waitDialog = new WaitDialog(this);
            waitDialog->setAttribute(Qt::WA_DeleteOnClose);
            waitDialog->setMessage(QString("正在加载模型: %1").arg(QFileInfo(path).fileName()));
            waitDialog->setProgress(10);
            waitDialog->show();
            QApplication::processEvents();
            
            // 使用定时器延迟加载，让等待对话框有时间显示
            QTimer::singleShot(100, this, [this, path, waitDialog]() {
                try {
                    waitDialog->updateProgress(QString("正在解析模型文件..."), 30);
                    QApplication::processEvents();
                    
                    if (auto* v = qobject_cast<OSGWidget*>(centralWidget())) {
                        waitDialog->updateProgress(QString("正在构建场景图..."), 50);
                        QApplication::processEvents();
                        
                        if (v->loadModel(path)) {
                            waitDialog->updateProgress(QString("正在构建节点树..."), 80);
                            QApplication::processEvents();
                            buildTree(v->currentNode());
                            
                            waitDialog->updateProgress(QString("加载完成！"), 100);
                            QApplication::processEvents();
                            
                            // 延迟关闭对话框
                            QTimer::singleShot(500, waitDialog, &WaitDialog::closeDialog);
                        } else {
                            waitDialog->setMessage(QString("加载失败: %1").arg(QFileInfo(path).fileName()));
                            waitDialog->setProgress(0);
                            QTimer::singleShot(2000, waitDialog, &WaitDialog::closeDialog);
                        }
                    }
                } catch (const std::exception& e) {
                    qCritical() << "加载模型时发生异常:" << e.what();
                    waitDialog->setMessage(QString("加载失败: %1").arg(e.what()));
                    waitDialog->setProgress(0);
                    QTimer::singleShot(2000, waitDialog, &WaitDialog::closeDialog);
                } catch (...) {
                    qCritical() << "加载模型时发生未知异常";
                    waitDialog->setMessage(QString("加载失败: 未知错误"));
                    waitDialog->setProgress(0);
                    QTimer::singleShot(2000, waitDialog, &WaitDialog::closeDialog);
                }
            });
        } catch (const std::exception& e) {
            qCritical() << "创建等待对话框时发生异常:" << e.what();
            QMessageBox::critical(this, QString("错误"), QString("无法加载模型: %1").arg(e.what()));
        } catch (...) {
            qCritical() << "创建等待对话框时发生未知异常";
            QMessageBox::critical(this, QString("错误"), QString("无法加载模型: 未知错误"));
        }
    });

    auto* viewMenu = menuBar()->addMenu(QString("视图"));
    auto* orthoAct = viewMenu->addAction(QString("正交视图"));
    orthoAct->setCheckable(true);
    orthoAct->setChecked(true);
    connect(orthoAct, &QAction::toggled, this, [this](bool on){
        if (auto* v = qobject_cast<OSGWidget*>(centralWidget())) v->setOrthographic(on);
    });
    auto* stdViewMenu = viewMenu->addMenu(QString("标准视图"));
    auto* frontAct = stdViewMenu->addAction(QString("前视"));
    auto* backAct = stdViewMenu->addAction(QString("后视"));
    auto* leftAct = stdViewMenu->addAction(QString("左视"));
    auto* rightAct = stdViewMenu->addAction(QString("右视"));
    auto* topAct = stdViewMenu->addAction(QString("顶视"));
    auto* bottomAct = stdViewMenu->addAction(QString("底视"));
    connect(frontAct, &QAction::triggered, this, [this](){ if (auto* v = qobject_cast<OSGWidget*>(centralWidget())) v->setStandardView(OSGWidget::Front); });
    connect(backAct, &QAction::triggered, this, [this](){ if (auto* v = qobject_cast<OSGWidget*>(centralWidget())) v->setStandardView(OSGWidget::Back); });
    connect(leftAct, &QAction::triggered, this, [this](){ if (auto* v = qobject_cast<OSGWidget*>(centralWidget())) v->setStandardView(OSGWidget::Left); });
    connect(rightAct, &QAction::triggered, this, [this](){ if (auto* v = qobject_cast<OSGWidget*>(centralWidget())) v->setStandardView(OSGWidget::Right); });
    connect(topAct, &QAction::triggered, this, [this](){ if (auto* v = qobject_cast<OSGWidget*>(centralWidget())) v->setStandardView(OSGWidget::Top); });
    connect(bottomAct, &QAction::triggered, this, [this](){ if (auto* v = qobject_cast<OSGWidget*>(centralWidget())) v->setStandardView(OSGWidget::Bottom); });

    auto* sceneMenu = menuBar()->addMenu(QString("场景"));
    auto* clearAct = sceneMenu->addAction(QString("清空场景"));
    connect(clearAct, &QAction::triggered, this, [this](){
        if (auto* v = qobject_cast<OSGWidget*>(centralWidget())) v->clearSceneGraph();
        buildTree(nullptr);
    });
}

MainWindow::~MainWindow() {}

void MainWindow::buildTree(osg::Node* node) {
    _treeModel->removeRows(0, _treeModel->rowCount());
    if (!node) return;
    std::function<QStandardItem*(osg::Node*)> makeItem = [&](osg::Node* n) -> QStandardItem* {
        auto* item = new QStandardItem(QString::fromStdString(n->getName().empty() ? std::string(n->className()) : n->getName()));
        auto* group = n->asGroup();
        if (group) {
            for (unsigned int i = 0; i < group->getNumChildren(); ++i) {
                QStandardItem* childItem = makeItem(group->getChild(i));
                if (childItem) item->appendRow(childItem);
            }
        }
        return item;
    };
    QStandardItem* rootItem = makeItem(node);
    if (rootItem) _treeModel->appendRow(rootItem);
    _treeView->expandAll();
}

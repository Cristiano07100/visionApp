#include "MainWindow.h"
#include "ResultModel.h"
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QTableView>
#include <QSplitter>
#include <QHeaderView>
#include <QMenuBar>
#include <QStatusBar>
#include <QImage>
#include <QPixmap>
#include <opencv2/imgproc.hpp>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("工业视觉检测软件");
    resize(1200, 800);

    // 1) 画面：画布 + 取景框
    scene_ = new QGraphicsScene(this);
    view_  = new QGraphicsView(scene_, this);

    // 2) 结果表：模型 + 视图
    model_ = new ResultModel(this);
    table_ = new QTableView(this);
    table_->setModel(model_);                              // 把数据模型挂给表格
    table_->horizontalHeader()->setStretchLastSection(true);
    table_->verticalHeader()->setDefaultSectionSize(24);
    table_->setEditTriggers(QAbstractItemView::NoEditTriggers);  // 只读，别让人改成乱码

    // 3) 左右分栏：画面 | 结果表（可拖分隔条）
    QSplitter* splitter = new QSplitter(Qt::Horizontal, this);
    splitter->addWidget(view_);
    splitter->addWidget(table_);
    splitter->setStretchFactor(0, 3);
    splitter->setStretchFactor(1, 1);
    splitter->setSizes(QList<int>{750, 300});
    setCentralWidget(splitter);

    menuBar()->addMenu("文件");
    statusBar()->showMessage("就绪");
}

void MainWindow::showImage(const cv::Mat& bgr)
{
    if (bgr.empty()) return;

    cv::Mat rgb;
    cv::cvtColor(bgr, rgb, cv::COLOR_BGR2RGB);
    QImage img(rgb.data, rgb.cols, rgb.rows,
               static_cast<int>(rgb.step), QImage::Format_RGB888);
    QPixmap pix = QPixmap::fromImage(img.copy());
    scene_->clear();
    scene_->addPixmap(pix);
    scene_->setSceneRect(pix.rect());
    view_->fitInView(pix.rect(), Qt::KeepAspectRatio);
}

void MainWindow::onResult(const DetectResult& r)
{
    model_->addResult(r);          // 新加：这一帧的结果写进表里

    statusBar()->showMessage(QString("帧 %1  %2  缺陷 %3")
                                 .arg(r.frameId)
                                 .arg(r.ok ? "OK" : "NG")
                                 .arg(r.defects.size()));
}

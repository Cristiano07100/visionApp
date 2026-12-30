#include "MainWindow.h"
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QMenuBar>
#include <QStatusBar>
#include <QImage>
#include <QPixmap>
#include <opencv2/imgproc.hpp>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow{parent}
{
    setWindowTitle("工业视觉检测软件");
    resize(1200, 800);


    this->scene_ =new QGraphicsScene(this);//画布
    this->view_ =new QGraphicsView(scene_,this);//取景框
    setCentralWidget(view_);

    menuBar()->addMenu("文件");
    statusBar()->showMessage("就绪");

}

void MainWindow::showImage(const cv::Mat &bgr)
{
    if(bgr.empty())
        return;

    cv::Mat rgb;
    cv::cvtColor(bgr,rgb,cv::COLOR_BGR2RGB);
    QImage img(rgb.data,rgb.cols,rgb.rows,static_cast<int>(rgb.step),QImage::Format_RGB888);
    QPixmap pix =QPixmap::fromImage(img.copy());
    scene_->clear();
    scene_->addPixmap(pix);
    scene_->setSceneRect(pix.rect());
    view_->fitInView(pix.rect(),Qt::KeepAspectRatio);
}

void MainWindow::onResult(const DetectResult &r)
{
    statusBar()->showMessage(QString("帧 %1  %2  缺陷 %3")
                                 .arg(r.frameId)
                                 .arg(r.ok ? "OK" : "NG")
                                 .arg(r.defects.size()));

}

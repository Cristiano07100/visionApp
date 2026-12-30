#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#pragma once
#include <QMainWindow>
#include <opencv2/core.hpp>
class QGraphicsScene;
class QGraphicsView;
#include "core/DetectResult.h"
class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    void showImage(const cv::Mat& bgr);
public slots:
    void onResult(const DetectResult& r);
signals:

private:
    QGraphicsScene* scene_ ;
    QGraphicsView*  view_  ;
};

#endif // MAINWINDOW_H

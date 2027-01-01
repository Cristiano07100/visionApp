#pragma once
#include <QMainWindow>
#include <opencv2/core.hpp>
#include "core/DetectResult.h"

class QGraphicsScene;
class QGraphicsView;
class QTableView;
class ResultModel;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    void showImage(const cv::Mat& bgr);

public slots:
    void onResult(const DetectResult& r);

private:
    QGraphicsScene* scene_ = nullptr;
    QGraphicsView*  view_  = nullptr;
    QTableView*     table_ = nullptr;
    ResultModel*    model_ = nullptr;
};

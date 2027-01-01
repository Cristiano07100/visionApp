#pragma once
#include <QAbstractTableModel>
#include <vector>
#include "core/DetectResult.h"

class ResultModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    explicit ResultModel(QObject *parent = nullptr);
    int rowCount(const QModelIndex& parent = {}) const override;
    int columnCount(const QModelIndex& parent = {}) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation o,
                        int role = Qt::DisplayRole) const override;

    void addResult(const DetectResult& r);
    void clear();
signals:

private:
    std::vector<DetectResult> rows_;
};


#include "ResultModel.h"

ResultModel::ResultModel(QObject *parent)
    : QAbstractTableModel{parent}
{

}

int ResultModel::rowCount(const QModelIndex &parent) const
{
    return this->rows_.size();

}

int ResultModel::columnCount(const QModelIndex &parent) const
{
    return 5;   // 帧号 / 结果 / 缺陷数 / 宽(mm) / 高(mm)
}

QVariant ResultModel::data(const QModelIndex& idx, int role) const
{
    if (role != Qt::DisplayRole || !idx.isValid()) return {};

    const DetectResult& r = rows_[static_cast<size_t>(idx.row())];

    switch (idx.column()) {
    case 0: return QString::number(r.frameId);
    case 1: return r.ok ? "OK" : "NG";
    case 2: return static_cast<int>(r.defects.size());
    case 3: return r.defects.empty()
                   ? QString("-")
                   : QString::number(r.defects[0].width_mm, 'f', 2);
    case 4: return r.defects.empty()
                   ? QString("-")
                   : QString::number(r.defects[0].height_mm, 'f', 2);
    }
    return {};
}

QVariant ResultModel::headerData(int section, Qt::Orientation o, int role) const
{
    if (role != Qt::DisplayRole || o != Qt::Horizontal) return {};
    switch (section) {
    case 0: return QString("帧号");
    case 1: return QString("结果");
    case 2: return QString("缺陷数");
    case 3: return QString("宽(mm)");
    case 4: return QString("高(mm)");
    }
    return {};

}
void ResultModel::addResult(const DetectResult& r)
{
    const int n = static_cast<int>(rows_.size());
    beginInsertRows(QModelIndex(), n, n);   // 喊：要在第 n 行插一行
    rows_.push_back(r);                     // 插
    endInsertRows();                        // 喊：插完了，让表刷新
}

void ResultModel::clear()
{
    beginResetModel();                      // 喊：整表要重置
    rows_.clear();                          // 清空
    endResetModel();                        // 喊：重置完了
}

#ifndef FILETABLEMODEL_H
#define FILETABLEMODEL_H

#include <QAbstractTableModel>
#include <QVector>
#include "scanner.h"

class FileTableModel : public QAbstractTableModel {
    Q_OBJECT
public:
    explicit FileTableModel(QObject *parent = nullptr);

    void setFiles(const QVector<FileEntry> &files);
    FileEntry getFile(int row) const;

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

private:
    QVector<FileEntry> m_files;
    QString formatSize(qint64 size) const;
};

#endif // FILETABLEMODEL_H

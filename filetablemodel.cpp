#include "filetablemodel.h"

FileTableModel::FileTableModel(QObject *parent)
    : QAbstractTableModel(parent)
{
}

void FileTableModel::setFiles(const QVector<FileEntry> &files)
{
    beginResetModel();
    m_files = files;
    endResetModel();
}

FileEntry FileTableModel::getFile(int row) const
{
    if (row >= 0 && row < m_files.size()) {
        return m_files[row];
    }
    return FileEntry();
}

int FileTableModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) return 0;
    return m_files.size();
}

int FileTableModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid()) return 0;
    return 3;
}

QString FileTableModel::formatSize(qint64 size) const
{
    const qint64 kb = 1024;
    const qint64 mb = kb * 1024;
    const qint64 gb = mb * 1024;

    if (size >= gb) return QString::number((double)size / gb, 'f', 2) + " GB";
    if (size >= mb) return QString::number((double)size / mb, 'f', 2) + " MB";
    if (size >= kb) return QString::number((double)size / kb, 'f', 2) + " KB";
    return QString::number(size) + " B";
}

QVariant FileTableModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_files.size())
        return QVariant();

    const FileEntry &entry = m_files[index.row()];

    if (role == Qt::DisplayRole) {
        switch (index.column()) {
            case 0: return entry.fileName;
            case 1: return formatSize(entry.size);
            case 2: return entry.path;
        }
    } else if (role == Qt::UserRole) {
        return entry.size;
    }

    return QVariant();
}

QVariant FileTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role == Qt::DisplayRole && orientation == Qt::Horizontal) {
        switch (section) {
            case 0: return "Nazwa pliku";
            case 1: return "Rozmiar";
            case 2: return "Ścieżka";
        }
    }
    return QVariant();
}

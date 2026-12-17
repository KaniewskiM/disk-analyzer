#ifndef SCANNER_H
#define SCANNER_H

#include <QThread>
#include <QHash>
#include <QString>
#include <QFileInfo>
#include <QVector>
#include <QMutex>

struct FileEntry {
    QString fileName;
    QString path;
    qint64 size;
    QString type;
};

struct FileStats {
    qint64 totalSize = 0;
    qint64 fileCount = 0;
    qint64 folderCount = 0;
    QHash<QString, qint64> directorySizes;
    QVector<FileEntry> allFiles;
    QHash<QString, qint64> sizeByExtension;
};

class ScanWorker : public QThread {
    Q_OBJECT
public:
    explicit ScanWorker(const QString &path, QObject *parent = nullptr);
    void stop();
    FileStats getStats();

signals:
    void progressUpdated(int scannedFiles, qint64 totalSize, const QString &currentPath);
    void scanFinished();
    void scanError(const QString &errorMsg);

protected:
    void run() override;

private:
    QString m_path;
    bool m_cancel;
    FileStats m_stats;
    QMutex m_mutex;
    
    void processFile(const QFileInfo &info);
};

#endif // SCANNER_H

#include "scanner.h"
#include <QDirIterator>
#include <QDir>
#include <QDebug>
#include <algorithm>
#include <QMutexLocker>

ScanWorker::ScanWorker(const QString &path, QObject *parent)
    : QThread(parent), m_path(path), m_cancel(false)
{
}

void ScanWorker::stop()
{
    m_cancel = true;
}

FileStats ScanWorker::getStats()
{
    QMutexLocker locker(&m_mutex);
    return m_stats;
}

void ScanWorker::processFile(const QFileInfo &info)
{
    qint64 size = info.size();
    m_stats.totalSize += size;
    m_stats.fileCount++;
    
    QString ext = info.suffix().toLower();
    if (!ext.isEmpty()) {
        m_stats.sizeByExtension[ext] += size;
    } else {
        m_stats.sizeByExtension["inny"] += size;
    }
    
    // Obliczanie rozmiarów katalogów w górę struktury drzewa
    QString dirPath = info.absolutePath();
    while (dirPath.startsWith(m_path) || dirPath == m_path) {
        m_stats.directorySizes[dirPath] += size;
        QString parentDir = QFileInfo(dirPath).absolutePath();
        if (parentDir == dirPath || parentDir.isEmpty()) break; // Osiągnięto root
        dirPath = parentDir;
    }
    
    // Zbierz wszystkie pliki
    FileEntry entry;
    entry.fileName = info.fileName();
    entry.path = info.absoluteFilePath();
    entry.size = size;
    entry.type = ext;
    m_stats.allFiles.append(entry);
}

void ScanWorker::run()
{
    {
        QMutexLocker locker(&m_mutex);
        m_stats = FileStats();
    }
    
    QDirIterator it(m_path, QDir::Files | QDir::Dirs | QDir::NoDotAndDotDot | QDir::Hidden | QDir::System, QDirIterator::Subdirectories);
    
    int filesScannedLastEmit = 0;
    
    while (it.hasNext()) {
        if (m_cancel) break;
        
        QString filePath = it.next();
        QFileInfo info = it.fileInfo();
        
        if (info.isSymLink()) continue; // Ignoruj skróty, by uniknąć pętli
        
        if (info.isFile()) {
            QMutexLocker locker(&m_mutex);
            processFile(info);
        } else if (info.isDir()) {
            QMutexLocker locker(&m_mutex);
            m_stats.folderCount++;
            if (!m_stats.directorySizes.contains(info.absoluteFilePath())) {
                m_stats.directorySizes[info.absoluteFilePath()] = 0;
            }
        }
        
        if (m_stats.fileCount - filesScannedLastEmit > 500) {
            emit progressUpdated(m_stats.fileCount, m_stats.totalSize, filePath);
            filesScannedLastEmit = m_stats.fileCount;
        }
    }
    
    // Ostateczne sortowanie
    {
        QMutexLocker locker(&m_mutex);
        std::sort(m_stats.allFiles.begin(), m_stats.allFiles.end(), [](const FileEntry &a, const FileEntry &b) {
            return a.size > b.size;
        });
    }
    
    if (!m_cancel) {
        emit scanFinished();
    }
}

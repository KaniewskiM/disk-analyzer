#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTreeWidget>
#include <QTableWidget>
#include <QTableView>
#include <QProgressBar>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include "scanner.h"
#include "filetablemodel.h"
#include "aianalyzer.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onScanClicked();
    void onStopClicked();
    void onSelectDirectoryClicked();
    void onProgressUpdated(int scannedFiles, qint64 totalSize, const QString &currentPath);
    void onScanFinished();
    void onTreeItemExpanded(QTreeWidgetItem *item);
    void onDeleteSelectedClicked();
    
    // AI slots
    void onAiAnalyzeClicked();
    void onAiFinished(const QVector<AiRecommendation> &recommendations);
    void onAiError(const QString &errorMsg);

private:
    void setupUi();
    void populateDashboard();
    void populateFileTree(const QString &path, QTreeWidgetItem *parentItem = nullptr);
    QString formatSize(qint64 size);
    
    ScanWorker *m_worker;
    FileStats m_currentStats;
    QString m_currentScanPath;
    
    FileTableModel *m_allFilesModel;
    AiAnalyzer *m_aiAnalyzer;

    // UI Elements
    QLineEdit *m_pathEdit;
    QPushButton *m_scanBtn;
    QPushButton *m_stopBtn;
    QLabel *m_statusLabel;
    QLabel *m_totalSizeLabel;
    QProgressBar *m_progressBar;
    
    QTableWidget *m_topFilesTable;
    QTreeWidget *m_fileTree;
    
    QTableView *m_allFilesView;
    QLineEdit *m_apiKeyEdit;
    QTreeWidget *m_aiResultsTree;
};

#endif // MAINWINDOW_H

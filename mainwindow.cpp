#include "mainwindow.h"
#include "stylesheet.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTabWidget>
#include <QFileDialog>
#include <QHeaderView>
#include <QMessageBox>
#include <QDir>
#include <QDesktopServices>
#include <QUrl>
#include <QFileInfo>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), m_worker(nullptr)
{
    m_allFilesModel = new FileTableModel(this);
    m_aiAnalyzer = new AiAnalyzer(this);
    
    connect(m_aiAnalyzer, &AiAnalyzer::analysisFinished, this, &MainWindow::onAiFinished);
    connect(m_aiAnalyzer, &AiAnalyzer::analysisError, this, &MainWindow::onAiError);

    setupUi();
    setStyleSheet(DarkModeStyle);
    resize(1100, 750);
    setWindowTitle("Analizator Dysku 2.0 (AI Edition)");
}

MainWindow::~MainWindow()
{
    if (m_worker && m_worker->isRunning()) {
        m_worker->stop();
        m_worker->wait();
    }
}

void MainWindow::setupUi()
{
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    
    // Panel górny
    QHBoxLayout *topPanel = new QHBoxLayout();
    m_pathEdit = new QLineEdit();
    m_pathEdit->setPlaceholderText("Wybierz ścieżkę do skanowania (np. C:\\)");
    
    QPushButton *browseBtn = new QPushButton("Przeglądaj...");
    m_scanBtn = new QPushButton("Skanuj");
    m_stopBtn = new QPushButton("Zatrzymaj");
    m_stopBtn->setEnabled(false);

    topPanel->addWidget(m_pathEdit);
    topPanel->addWidget(browseBtn);
    topPanel->addWidget(m_scanBtn);
    topPanel->addWidget(m_stopBtn);
    mainLayout->addLayout(topPanel);

    // Status
    m_statusLabel = new QLabel("Gotowy do skanowania.");
    m_progressBar = new QProgressBar();
    m_progressBar->setRange(0, 0); 
    m_progressBar->setVisible(false);
    
    QHBoxLayout *statusLayout = new QHBoxLayout();
    statusLayout->addWidget(m_statusLabel);
    statusLayout->addWidget(m_progressBar);
    mainLayout->addLayout(statusLayout);

    QTabWidget *tabs = new QTabWidget();
    mainLayout->addWidget(tabs);

    // 1. Dashboard
    QWidget *dashWidget = new QWidget();
    QVBoxLayout *dashLayout = new QVBoxLayout(dashWidget);
    m_totalSizeLabel = new QLabel("Skonfiguruj skanowanie, aby zobaczyć statystyki.");
    QFont font = m_totalSizeLabel->font();
    font.setPointSize(18); font.setBold(true);
    m_totalSizeLabel->setFont(font);
    
    m_topFilesTable = new QTableWidget(0, 3);
    m_topFilesTable->setHorizontalHeaderLabels({"Nazwa pliku", "Rozmiar", "Ścieżka"});
    m_topFilesTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_topFilesTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    
    dashLayout->addWidget(m_totalSizeLabel);
    dashLayout->addWidget(new QLabel("Top 100 największych plików:"));
    dashLayout->addWidget(m_topFilesTable);
    tabs->addTab(dashWidget, "Podsumowanie");

    // 2. Eksplorator dysku
    QWidget *explorerWidget = new QWidget();
    QVBoxLayout *expLayout = new QVBoxLayout(explorerWidget);
    m_fileTree = new QTreeWidget();
    m_fileTree->setHeaderLabels({"Nazwa", "Rozmiar", "Typ"});
    m_fileTree->setSelectionMode(QAbstractItemView::ExtendedSelection);
    m_fileTree->setColumnWidth(0, 400);
    
    QPushButton *deleteBtn = new QPushButton("Usuń zaznaczone (Eksplorator)");
    deleteBtn->setStyleSheet("background-color: #d32f2f;");
    expLayout->addWidget(m_fileTree);
    expLayout->addWidget(deleteBtn);
    tabs->addTab(explorerWidget, "Eksplorator dysku");

    // 3. Wszystkie pliki
    QWidget *allFilesWidget = new QWidget();
    QVBoxLayout *allLayout = new QVBoxLayout(allFilesWidget);
    m_allFilesView = new QTableView();
    m_allFilesView->setModel(m_allFilesModel);
    m_allFilesView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_allFilesView->setSelectionBehavior(QAbstractItemView::SelectRows);
    allLayout->addWidget(m_allFilesView);
    tabs->addTab(allFilesWidget, "Wszystkie pliki");

    // 4. Asystent AI
    QWidget *aiWidget = new QWidget();
    QVBoxLayout *aiLayout = new QVBoxLayout(aiWidget);
    
    QHBoxLayout *aiTopLayout = new QHBoxLayout();
    m_apiKeyEdit = new QLineEdit();
    m_apiKeyEdit->setPlaceholderText("Wklej klucz API Gemini...");
    m_apiKeyEdit->setEchoMode(QLineEdit::Password);
    
    QPushButton *aiStartBtn = new QPushButton("Uruchom analizę AI");
    aiStartBtn->setStyleSheet("background-color: #00bfa5; color: black;");
    
    aiTopLayout->addWidget(m_apiKeyEdit);
    aiTopLayout->addWidget(aiStartBtn);
    
    m_aiResultsTree = new QTreeWidget();
    m_aiResultsTree->setHeaderLabels({"Plik", "Kategoria", "Powód (AI)", "Ścieżka"});
    m_aiResultsTree->setColumnWidth(0, 250);
    m_aiResultsTree->setColumnWidth(1, 100);
    m_aiResultsTree->setColumnWidth(2, 400);
    m_aiResultsTree->setSelectionMode(QAbstractItemView::ExtendedSelection);
    
    QPushButton *aiDeleteBtn = new QPushButton("Usuń zaznaczone śmieci");
    aiDeleteBtn->setStyleSheet("background-color: #d32f2f;");

    aiLayout->addLayout(aiTopLayout);
    aiLayout->addWidget(new QLabel("Sztuczna inteligencja przeanalizuje największe pliki i wskaże te, które można bezpiecznie usunąć."));
    aiLayout->addWidget(m_aiResultsTree);
    aiLayout->addWidget(aiDeleteBtn);
    tabs->addTab(aiWidget, "Asystent AI");

    // Connects
    connect(browseBtn, &QPushButton::clicked, this, &MainWindow::onSelectDirectoryClicked);
    connect(m_scanBtn, &QPushButton::clicked, this, &MainWindow::onScanClicked);
    connect(m_stopBtn, &QPushButton::clicked, this, &MainWindow::onStopClicked);
    connect(m_fileTree, &QTreeWidget::itemExpanded, this, &MainWindow::onTreeItemExpanded);
    connect(deleteBtn, &QPushButton::clicked, this, &MainWindow::onDeleteSelectedClicked);
    
    connect(aiStartBtn, &QPushButton::clicked, this, &MainWindow::onAiAnalyzeClicked);
    connect(aiDeleteBtn, &QPushButton::clicked, this, [this](){
        QList<QTreeWidgetItem*> selected = m_aiResultsTree->selectedItems();
        if (selected.isEmpty()) return;
        int ret = QMessageBox::warning(this, "Usuwanie", 
            QString("Czy usunąć %1 wybranych plików z rekomendacji AI?").arg(selected.size()),
            QMessageBox::Yes | QMessageBox::No);
        if (ret == QMessageBox::Yes) {
            for (QTreeWidgetItem *item : selected) {
                QString path = item->text(3);
                if (QFile::remove(path)) {
                    delete item;
                }
            }
        }
    });
}

void MainWindow::onSelectDirectoryClicked()
{
    QString dir = QFileDialog::getExistingDirectory(this, "Wybierz katalog do skanowania", "C:\\");
    if (!dir.isEmpty()) {
        m_pathEdit->setText(dir);
    }
}

void MainWindow::onScanClicked()
{
    QString path = m_pathEdit->text();
    if (path.isEmpty() || !QDir(path).exists()) {
        QMessageBox::warning(this, "Błąd", "Podana ścieżka nie istnieje.");
        return;
    }

    if (m_worker && m_worker->isRunning()) return;

    m_currentScanPath = path;
    m_fileTree->clear();
    m_topFilesTable->setRowCount(0);
    
    m_worker = new ScanWorker(path, this);
    connect(m_worker, &ScanWorker::progressUpdated, this, &MainWindow::onProgressUpdated);
    connect(m_worker, &ScanWorker::scanFinished, this, &MainWindow::onScanFinished);
    
    m_progressBar->setVisible(true);
    m_scanBtn->setEnabled(false);
    m_stopBtn->setEnabled(true);
    
    m_worker->start();
}

void MainWindow::onStopClicked()
{
    if (m_worker) {
        m_worker->stop();
        m_statusLabel->setText("Zatrzymywanie skanowania...");
        m_stopBtn->setEnabled(false);
    }
}

QString MainWindow::formatSize(qint64 size)
{
    const qint64 kb = 1024;
    const qint64 mb = kb * 1024;
    const qint64 gb = mb * 1024;

    if (size >= gb) return QString::number((double)size / gb, 'f', 2) + " GB";
    if (size >= mb) return QString::number((double)size / mb, 'f', 2) + " MB";
    if (size >= kb) return QString::number((double)size / kb, 'f', 2) + " KB";
    return QString::number(size) + " B";
}

void MainWindow::onProgressUpdated(int scannedFiles, qint64 totalSize, const QString &currentPath)
{
    m_statusLabel->setText(QString("Przeskanowano plików: %1 | Łączny rozmiar: %2\nSkanowanie: %3")
                           .arg(scannedFiles).arg(formatSize(totalSize)).arg(currentPath));
}

void MainWindow::onScanFinished()
{
    m_progressBar->setVisible(false);
    m_scanBtn->setEnabled(true);
    m_stopBtn->setEnabled(false);
    
    m_currentStats = m_worker->getStats();
    m_statusLabel->setText(QString("Zakończono! Zeskanowano %1 plików, %2 folderów.")
                           .arg(m_currentStats.fileCount).arg(m_currentStats.folderCount));
    
    populateDashboard();
    populateFileTree(m_currentScanPath, nullptr);
    
    m_allFilesModel->setFiles(m_currentStats.allFiles);
    
    m_worker->deleteLater();
    m_worker = nullptr;
}

void MainWindow::populateDashboard()
{
    m_totalSizeLabel->setText(QString("Całkowita objętość: %1").arg(formatSize(m_currentStats.totalSize)));
    
    int limit = qMin(m_currentStats.allFiles.size(), 100);
    m_topFilesTable->setRowCount(limit);
    for (int i = 0; i < limit; ++i) {
        const FileEntry &entry = m_currentStats.allFiles[i];
        QTableWidgetItem *nameItem = new QTableWidgetItem(entry.fileName);
        QTableWidgetItem *sizeItem = new QTableWidgetItem(formatSize(entry.size));
        QTableWidgetItem *pathItem = new QTableWidgetItem(entry.path);
        
        m_topFilesTable->setItem(i, 0, nameItem);
        m_topFilesTable->setItem(i, 1, sizeItem);
        m_topFilesTable->setItem(i, 2, pathItem);
    }
}

void MainWindow::populateFileTree(const QString &path, QTreeWidgetItem *parentItem)
{
    QDir dir(path);
    QFileInfoList entries = dir.entryInfoList(QDir::Dirs | QDir::Files | QDir::NoDotAndDotDot | QDir::Hidden | QDir::System);
    
    std::sort(entries.begin(), entries.end(), [this](const QFileInfo &a, const QFileInfo &b) {
        qint64 sizeA = a.isDir() ? m_currentStats.directorySizes.value(a.absoluteFilePath(), 0) : a.size();
        qint64 sizeB = b.isDir() ? m_currentStats.directorySizes.value(b.absoluteFilePath(), 0) : b.size();
        return sizeA > sizeB;
    });

    for (const QFileInfo &info : entries) {
        QTreeWidgetItem *item = new QTreeWidgetItem();
        item->setText(0, info.fileName());
        item->setData(0, Qt::UserRole, info.absoluteFilePath());
        item->setData(0, Qt::UserRole + 1, info.isDir());
        
        if (info.isDir()) {
            qint64 dirSize = m_currentStats.directorySizes.value(info.absoluteFilePath(), 0);
            item->setText(1, formatSize(dirSize));
            item->setText(2, "Folder");
            
            QTreeWidgetItem *dummy = new QTreeWidgetItem(item);
            dummy->setText(0, "Ładowanie...");
        } else {
            item->setText(1, formatSize(info.size()));
            item->setText(2, info.suffix().toUpper());
        }
        
        if (parentItem) {
            parentItem->addChild(item);
        } else {
            m_fileTree->addTopLevelItem(item);
        }
    }
}

void MainWindow::onTreeItemExpanded(QTreeWidgetItem *item)
{
    if (item->childCount() == 1 && item->child(0)->text(0) == "Ładowanie...") {
        item->takeChild(0);
        QString path = item->data(0, Qt::UserRole).toString();
        populateFileTree(path, item);
    }
}

void MainWindow::onDeleteSelectedClicked()
{
    QList<QTreeWidgetItem*> selected = m_fileTree->selectedItems();
    if (selected.isEmpty()) return;
    
    int ret = QMessageBox::warning(this, "Usuwanie", 
        QString("Czy na pewno chcesz usunąć %1 wybranych elementów? Akcja jest nieodwracalna!").arg(selected.size()),
        QMessageBox::Yes | QMessageBox::No);
        
    if (ret == QMessageBox::Yes) {
        for (QTreeWidgetItem *item : selected) {
            QString path = item->data(0, Qt::UserRole).toString();
            bool isDir = item->data(0, Qt::UserRole + 1).toBool();
            
            bool success = false;
            if (isDir) {
                success = QDir(path).removeRecursively();
            } else {
                success = QFile::remove(path);
            }
            
            if (success) {
                delete item; 
            }
        }
        QMessageBox::information(this, "Sukces", "Pomyślnie usunięto wybrane pliki.");
    }
}

// AI slots
void MainWindow::onAiAnalyzeClicked()
{
    if (m_currentStats.allFiles.isEmpty()) {
        QMessageBox::information(this, "Brak danych", "Najpierw zeskanuj dysk!");
        return;
    }
    
    m_aiResultsTree->clear();
    m_statusLabel->setText("AI analizuje pliki... Proszę czekać.");
    m_progressBar->setVisible(true);
    m_progressBar->setRange(0,0);
    
    m_aiAnalyzer->analyzeFiles(m_currentStats.allFiles, m_apiKeyEdit->text());
}

void MainWindow::onAiFinished(const QVector<AiRecommendation> &recommendations)
{
    m_progressBar->setVisible(false);
    m_statusLabel->setText("Analiza AI zakończona.");
    
    m_aiResultsTree->clear();
    for (const AiRecommendation &rec : recommendations) {
        QTreeWidgetItem *item = new QTreeWidgetItem(m_aiResultsTree);
        QFileInfo fi(rec.path);
        item->setText(0, fi.fileName());
        item->setText(1, rec.category);
        item->setText(2, rec.reason);
        item->setText(3, rec.path);
        
        if (rec.category == "JUNK") {
            item->setBackground(1, QColor(211, 47, 47, 100));
        } else if (rec.category == "KEEP") {
            item->setBackground(1, QColor(56, 142, 60, 100));
        } else {
            item->setBackground(1, QColor(245, 124, 0, 100));
        }
    }
}

void MainWindow::onAiError(const QString &errorMsg)
{
    m_progressBar->setVisible(false);
    m_statusLabel->setText("Błąd AI.");
    QMessageBox::critical(this, "Błąd AI", errorMsg);
}

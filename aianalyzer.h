#ifndef AIANALYZER_H
#define AIANALYZER_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QVector>
#include <QString>
#include "scanner.h"

struct AiRecommendation {
    QString path;
    QString category; 
    QString reason;
};

class AiAnalyzer : public QObject {
    Q_OBJECT
public:
    explicit AiAnalyzer(QObject *parent = nullptr);
    void analyzeFiles(const QVector<FileEntry> &files, const QString &apiKey);

signals:
    void analysisFinished(const QVector<AiRecommendation> &recommendations);
    void analysisError(const QString &errorMsg);

private slots:
    void onReplyFinished(QNetworkReply *reply);

private:
    QNetworkAccessManager *m_manager;
};

#endif // AIANALYZER_H

#include "aianalyzer.h"
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QUrl>

AiAnalyzer::AiAnalyzer(QObject *parent) : QObject(parent)
{
    m_manager = new QNetworkAccessManager(this);
    connect(m_manager, &QNetworkAccessManager::finished, this, &AiAnalyzer::onReplyFinished);
}

void AiAnalyzer::analyzeFiles(const QVector<FileEntry> &files, const QString &apiKey)
{
    if (apiKey.isEmpty()) {
        emit analysisError("Brak klucza API!");
        return;
    }

    int limit = qMin(files.size(), 1000);
    
    QString prompt = "Oto lista " + QString::number(limit) + " największych plików na dysku. Skategoryzuj te, które najprawdopodobniej są bezpieczne do usunięcia (np. temp, cache, logi, stare wersje). Zwróć dane WYŁĄCZNIE jako JSON w formacie:\n";
    prompt += "[\n  {\"path\": \"ścieżka\", \"category\": \"JUNK|MAYBE|KEEP\", \"reason\": \"Krótki powód po polsku dlaczego to śmieć/ważne\"}\n]\n";
    prompt += "Kategorie:\n- JUNK (Śmieci, Temp, Cache)\n- MAYBE (Instalatory, duże archiwa)\n- KEEP (Dokumenty, systemowe).\n\nLista plików:\n";
    
    for (int i = 0; i < limit; ++i) {
        prompt += files[i].path + "\n";
    }

    QUrl url("https://generativelanguage.googleapis.com/v1beta/models/gemini-1.5-flash:generateContent?key=" + apiKey);
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QJsonObject message;
    message["text"] = prompt;
    QJsonArray parts;
    parts.append(message);
    QJsonObject content;
    content["parts"] = parts;
    QJsonArray contents;
    contents.append(content);
    QJsonObject body;
    body["contents"] = contents;
    
    QJsonObject generationConfig;
    generationConfig["response_mime_type"] = "application/json";
    body["generationConfig"] = generationConfig;

    QByteArray data = QJsonDocument(body).toJson();
    m_manager->post(request, data);
}

void AiAnalyzer::onReplyFinished(QNetworkReply *reply)
{
    if (reply->error() != QNetworkReply::NoError) {
        emit analysisError("Błąd połączenia z API: " + reply->errorString());
        reply->deleteLater();
        return;
    }

    QByteArray response = reply->readAll();
    reply->deleteLater();

    QJsonDocument doc = QJsonDocument::fromJson(response);
    if (doc.isNull()) {
        emit analysisError("Błędna odpowiedź z API (nie-JSON).");
        return;
    }

    QJsonObject root = doc.object();
    QJsonArray candidates = root["candidates"].toArray();
    if (candidates.isEmpty()) {
        emit analysisError("API nie zwróciło kandydatów.");
        return;
    }

    QJsonObject contentObj = candidates[0].toObject()["content"].toObject();
    QJsonArray parts = contentObj["parts"].toArray();
    if (parts.isEmpty()) {
        emit analysisError("Brak tekstu w odpowiedzi API.");
        return;
    }

    QString jsonText = parts[0].toObject()["text"].toString();
    
    if (jsonText.startsWith("```json")) jsonText.remove(0, 7);
    if (jsonText.startsWith("```")) jsonText.remove(0, 3);
    if (jsonText.endsWith("```")) jsonText.chop(3);

    QJsonDocument resultDoc = QJsonDocument::fromJson(jsonText.toUtf8());
    QVector<AiRecommendation> recommendations;

    if (resultDoc.isArray()) {
        QJsonArray arr = resultDoc.array();
        for (const QJsonValue &val : arr) {
            QJsonObject obj = val.toObject();
            AiRecommendation rec;
            rec.path = obj["path"].toString();
            rec.category = obj["category"].toString();
            rec.reason = obj["reason"].toString();
            recommendations.append(rec);
        }
    } else {
        emit analysisError("AI nie zwróciło formatu tablicy JSON.");
        return;
    }

    emit analysisFinished(recommendations);
}

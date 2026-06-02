#pragma once
#include <QObject>
#include "sweeperengine.h"

class ScanWorker : public QObject {
    Q_OBJECT
private:
    QString m_path;
    qint64 calculateDirSize(const QString& path);

public:
    explicit ScanWorker(const QString& path);
    QString categorizeFile(const QString& filePath, bool isDir);

public slots:
    void doScan();

signals:
    void finished(const QList<FileNode>& items, qint64 totalSize);
    void progressUpdate(const QString& currentDirName);
};

#pragma once
#include <QString>
#include <QList>

struct FileNode {
    QString name;
    QString path;
    qint64 size;
    bool isDir;
    QString category;
};

class SweeperEngine {
private:
    QString m_rootPath;
    QList<FileNode> m_currentItems;
    qint64 m_totalSize;

public:
    SweeperEngine();
    void updateData(const QString& path, const QList<FileNode>& items, qint64 totalSize);
    bool deleteItem(const QString& path, bool isDir);

    QString rootPath() const { return m_rootPath; }
    qint64 totalSize() const { return m_totalSize; }
    const QList<FileNode>& currentItems() const { return m_currentItems; }

    static QString detectCategory(const QString& fileName, bool isDir);
    static QString formatSize(qint64 bytes);
};

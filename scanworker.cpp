#include "scanworker.h"
#include <QDir>
#include <QFileInfo>
#include <utility>

ScanWorker::ScanWorker(const QString& path) : m_path(path) {}

QString ScanWorker::categorizeFile(const QString& filePath, bool isDir) {
    if (isDir) return "Папки";

    QString ext = QFileInfo(filePath).suffix().toLower();

    if (ext == "jpg" || ext == "jpeg" || ext == "png" || ext == "gif" || ext == "bmp" || ext == "webp")
        return "Зображення";
    if (ext == "mp4" || ext == "mkv" || ext == "avi" || ext == "mov" || ext == "wmv")
        return "Відео";
    if (ext == "mp3" || ext == "wav" || ext == "flac" || ext == "ogg" || ext == "m4a")
        return "Аудіо";
    if (ext == "pdf" || ext == "doc" || ext == "docx" || ext == "txt" || ext == "xlsx" || ext == "pptx")
        return "Документи";
    if (ext == "rar" || ext == "zip" || ext == "7z" || ext == "tar" || ext == "gz")
        return "Архіви";
    if (ext == "exe" || ext == "msi" || ext == "bat" || ext == "com")
        return "Виконувані файли";
    if (ext == "lnk" || ext == "url")
        return "Ярлики";
    if (ext == "iso" || ext == "img")
        return "Образи дисків";
    if (ext == "dll" || ext == "sys" || ext == "ini")
        return "Системні файли";

    return "Інше";
}

qint64 ScanWorker::calculateDirSize(const QString& path) {
    qint64 size = 0;
    QDir dir(path);
    QFileInfoList list = dir.entryInfoList(QDir::Files | QDir::Dirs | QDir::NoDotAndDotDot | QDir::Hidden | QDir::System);

    for (const QFileInfo& fileInfo : std::as_const(list)) {
        if (fileInfo.isDir() && !fileInfo.isSymLink()) {
            size += calculateDirSize(fileInfo.absoluteFilePath());
        } else {
            size += fileInfo.size();
        }
    }
    return size;
}

void ScanWorker::doScan() {
    QList<FileNode> items;
    qint64 totalSize = 0;
    QDir dir(m_path);
    QFileInfoList list = dir.entryInfoList(QDir::Files | QDir::Dirs | QDir::NoDotAndDotDot);

    for (const QFileInfo& fileInfo : std::as_const(list)) {
        emit progressUpdate(fileInfo.fileName());
        FileNode node;
        node.name = fileInfo.fileName();
        node.path = fileInfo.absoluteFilePath();
        node.isDir = fileInfo.isDir();
        node.category = categorizeFile(node.path, node.isDir);

        if (node.isDir) {
            node.size = calculateDirSize(node.path);
        } else {
            node.size = fileInfo.size();
        }

        totalSize += node.size;
        items.append(node);
    }

    std::sort(items.begin(), items.end(), [](const FileNode& a, const FileNode& b) {
        return a.size > b.size;
    });

    emit finished(items, totalSize);
}

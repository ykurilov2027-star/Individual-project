#include "sweeperengine.h"
#include <QDir>
#include <QFileInfo>

SweeperEngine::SweeperEngine() : m_totalSize(0) {}

void SweeperEngine::updateData(const QString& path, const QList<FileNode>& items, qint64 totalSize) {
    m_rootPath = path;
    m_currentItems = items;
    m_totalSize = totalSize;
}

bool SweeperEngine::deleteItem(const QString& path, bool isDir) {
    if (isDir) {
        return QDir(path).removeRecursively();
    } else {
        return QFile::remove(path);
    }
}

QString SweeperEngine::detectCategory(const QString& fileName, bool isDir) {
    if (isDir) return "Папка";

    QString ext = QFileInfo(fileName).suffix().toLower();
    if (ext == "mp4" || ext == "mkv" || ext == "avi" || ext == "mov") return "Відео";
    if (ext == "mp3" || ext == "wav" || ext == "flac" || ext == "ogg") return "Аудіо";
    if (ext == "zip" || ext == "rar" || ext == "7z" || ext == "tar") return "Архів";
    if (ext == "pdf" || ext == "docx" || ext == "txt" || ext == "xlsx") return "Документ";

    return "Інше";
}

QString SweeperEngine::formatSize(qint64 bytes) {
    double size = bytes;
    QStringList units = {"Б", "КБ", "МБ", "ГБ", "ТБ"};
    int unitIndex = 0;
    while (size >= 1024 && unitIndex < units.size() - 1) {
        size /= 1024;
        unitIndex++;
    }
    return QString("%1 %2").arg(size, 0, 'f', 2).arg(units[unitIndex]);
}

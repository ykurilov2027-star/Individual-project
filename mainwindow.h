#pragma once

#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QLabel>
#include <QThread>
#include <QDir>
#include "sweeperengine.h"
#include "spacechartwidget.h"
#include "statsdialog.h"
#include "logdialog.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    QLineEdit* m_pathInput;
    void onStartScan();

private slots:
    void onSelectDirectory();
    void onGoBack();
    void onScanProgress(const QString& currentDirName);
    void onScanFinished(const QList<FileNode>& items, qint64 totalSize);
    void onTableDoubleClicked(int row, int column);
    void onShowStats();
    void onShowLog();

private:
    void setupUI();
    void refreshTable();

    QPushButton* m_selectDirBtn;
    QPushButton* m_backBtn;
    QTableWidget* m_table;
    QLabel* m_statusLabel;

    SpaceChartWidget* m_treeMap;
    SweeperEngine m_engine;
    QThread* m_scanThread;
};

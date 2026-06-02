#include "mainwindow.h"
#include "scanworker.h"
#include "spacechartwidget.h"
#include "logdialog.h"
#include "statsdialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileDialog>
#include <QHeaderView>
#include <QProgressBar>
#include <QDebug>
#include <QPushButton>
#include <QSettings>
#include <QThread>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), m_scanThread(nullptr) {
    setMinimumSize(900, 650);
    setWindowTitle("SpaceSweeper Pro");
    setupUI();
}

MainWindow::~MainWindow() {
    if (m_scanThread) {
        m_scanThread->quit();
        m_scanThread->wait();
    }
}

void MainWindow::setupUI() {
    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(15, 15, 15, 15);
    mainLayout->setSpacing(10);

    QHBoxLayout* topLayout = new QHBoxLayout();
    m_pathInput = new QLineEdit(centralWidget);
    m_pathInput->setPlaceholderText("Введіть або оберіть шлях для сканування...");
    m_pathInput->setFixedHeight(40);

    m_selectDirBtn = new QPushButton("Огляд...", centralWidget);
    m_backBtn = new QPushButton("⟰ Вгору", centralWidget);
    m_backBtn->setEnabled(false);

    QPushButton* statsBtn = new QPushButton("📊 Статистика", centralWidget);
    QPushButton* logBtn = new QPushButton("🕒 Історія", centralWidget);

    topLayout->addWidget(m_pathInput);
    topLayout->addWidget(m_selectDirBtn);
    topLayout->addWidget(m_backBtn);
    topLayout->addWidget(statsBtn);
    topLayout->addWidget(logBtn);

    m_treeMap = new SpaceChartWidget(&m_engine, centralWidget);
    m_treeMap->setMinimumHeight(200);

    m_table = new QTableWidget(0, 5, centralWidget);
    m_table->setHorizontalHeaderLabels({"Елемент", "Категорія", "Розмір", "Відсоток", "Індикатор"});
    m_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_table->verticalHeader()->setVisible(false);
    m_table->setAlternatingRowColors(true);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setShowGrid(false);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);

    mainLayout->addLayout(topLayout);
    mainLayout->addWidget(m_treeMap);
    mainLayout->addWidget(m_table);

    this->setStyleSheet(R"(
        QMainWindow { background-color: #0f0f17; }

        QLineEdit {
            background: #1a1a2e; border: 1px solid #30304a; color: #e0e0e0;
            padding: 0 15px; border-radius: 8px; font-size: 14px;
        }
        QLineEdit:focus { border: 1px solid #7070ff; }

        QPushButton {
            background: #252545; color: #ffffff; border: none;
            padding: 8px 16px; border-radius: 8px; font-weight: 600;
        }
        QPushButton:hover { background: #353565; }
        QPushButton:pressed { background: #4a4a90; }

        QTableWidget {
            background: #161625; color: #d0d0d0; border: 1px solid #252535;
            selection-background-color: #2a2a4e; alternate-background-color: #1a1a2e;
        }

        QHeaderView::section {
            background: #202035; color: #a0a0c0; padding: 12px;
            border: none; border-bottom: 2px solid #303050; font-weight: bold;
        }

        QProgressBar {
            border: none; border-radius: 4px; background: #202035;
            text-align: center; color: #ffffff; font-size: 10px;
        }
        QProgressBar::chunk {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #6060ff, stop:1 #9090ff);
            border-radius: 4px;
        }
    )");

    connect(m_selectDirBtn, &QPushButton::clicked, this, &MainWindow::onSelectDirectory);
    connect(m_backBtn, &QPushButton::clicked, this, &MainWindow::onGoBack);
    connect(statsBtn, &QPushButton::clicked, this, &MainWindow::onShowStats);
    connect(logBtn, &QPushButton::clicked, this, &MainWindow::onShowLog);
    connect(m_table, &QTableWidget::cellDoubleClicked, this, &MainWindow::onTableDoubleClicked);
}

void MainWindow::onStartScan() {
    QString targetPath = m_pathInput->text().trimmed();
    if (targetPath.isEmpty() || !QDir(targetPath).exists()) return;

    m_selectDirBtn->setEnabled(false);
    m_backBtn->setEnabled(false);

    m_scanThread = new QThread();
    ScanWorker* worker = new ScanWorker(targetPath);
    worker->moveToThread(m_scanThread);

    connect(m_scanThread, &QThread::started, worker, &ScanWorker::doScan);
    connect(worker, &ScanWorker::progressUpdate, this, &MainWindow::onScanProgress);
    connect(worker, &ScanWorker::finished, this, &MainWindow::onScanFinished);
    connect(worker, &ScanWorker::finished, m_scanThread, &QThread::quit);
    connect(worker, &QObject::destroyed, worker, &QObject::deleteLater);
    connect(m_scanThread, &QThread::finished, m_scanThread, &QThread::deleteLater);

    m_scanThread->start();
}

void MainWindow::onScanProgress(const QString& currentDirName) {
    Q_UNUSED(currentDirName);
}

void MainWindow::onScanFinished(const QList<FileNode>& items, qint64 totalSize) {
    QSettings settings("MyCompany", "SpaceSweeperPro");
    QStringList history = settings.value("history").toStringList();
    QString path = m_pathInput->text().trimmed();

    history.prepend(path);
    if (history.size() > 50) history.removeLast();
    settings.setValue("history", history);

    m_engine.updateData(path, items, totalSize);
    refreshTable();
    m_treeMap->update();

    m_selectDirBtn->setEnabled(true);

    QDir currentDir(m_engine.rootPath());
    m_backBtn->setEnabled(currentDir.exists() && !currentDir.isRoot());

    m_scanThread = nullptr;
}

void MainWindow::refreshTable() {
    m_table->setRowCount(0);
    qint64 total = m_engine.totalSize();

    for (const auto& item : m_engine.currentItems()) {
        int row = m_table->rowCount();
        m_table->insertRow(row);

        m_table->setItem(row, 0, new QTableWidgetItem(item.name));
        m_table->setItem(row, 1, new QTableWidgetItem(item.category));
        m_table->setItem(row, 2, new QTableWidgetItem(SweeperEngine::formatSize(item.size)));

        double percentage = (total > 0) ? (static_cast<double>(item.size) * 100.0) / total : 0.0;
        m_table->setItem(row, 3, new QTableWidgetItem(QString("%1%").arg(qRound(percentage))));

        QProgressBar* bar = new QProgressBar(this);
        bar->setRange(0, 100);
        bar->setValue(static_cast<int>(percentage));
        bar->setAlignment(Qt::AlignCenter);
        m_table->setCellWidget(row, 4, bar);

        m_table->item(row, 0)->setData(Qt::UserRole, item.path);
        m_table->item(row, 1)->setData(Qt::UserRole, item.isDir);
    }
}

void MainWindow::onSelectDirectory() {
    QString dir = QFileDialog::getExistingDirectory(this, "Оберіть директорію");
    if (!dir.isEmpty()) {
        m_pathInput->setText(dir);
        onStartScan();
    }
}

void MainWindow::onTableDoubleClicked(int row, int column) {
    Q_UNUSED(column);
    if (m_table->item(row, 1)->data(Qt::UserRole).toBool()) {
        m_pathInput->setText(m_table->item(row, 0)->data(Qt::UserRole).toString());
        onStartScan();
    }
}

void MainWindow::onGoBack() {
    QDir currentDir(m_engine.rootPath());
    if (currentDir.cdUp()) {
        m_pathInput->setText(currentDir.absolutePath());
        onStartScan();
    }
}

void MainWindow::onShowStats() {
    StatsDialog dialog(&m_engine, this);
    dialog.exec();
}

void MainWindow::onShowLog() {
    LogDialog dialog(this);
    connect(&dialog, &LogDialog::requestScan, [this](const QString& path){
        m_pathInput->setText(path);
        onStartScan();
    });
    dialog.exec();
}

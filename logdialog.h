#pragma once
#include <QDialog>
#include <QVBoxLayout>
#include <QTableWidget>
#include <QHeaderView>
#include <QSettings>

class LogDialog : public QDialog {
    Q_OBJECT
public:
    explicit LogDialog(QWidget *parent = nullptr) : QDialog(parent) {
        setWindowTitle("Історія сканувань");
        setMinimumSize(600, 400);
        setStyleSheet(R"(
            QDialog { background: #1e1e2e; }
            QTableWidget {
                background: #181825;
                color: #cdd6f4;
                border: none;
                gridline-color: #313244;
            }
            QHeaderView::section {
                background: #313244;
                color: #cdd6f4;
                padding: 10px;
                border: none;
                font-weight: bold;
            }
        )");

        QVBoxLayout *layout = new QVBoxLayout(this);
        QTableWidget *table = new QTableWidget(0, 1, this);

        table->setHorizontalHeaderLabels({"Шляхи сканувань"});
        table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
        table->verticalHeader()->setVisible(false);
        table->setShowGrid(false);
        table->setSelectionBehavior(QAbstractItemView::SelectRows);
        table->setEditTriggers(QAbstractItemView::NoEditTriggers);

        QSettings settings("MyCompany", "SpaceSweeperPro");
        QStringList history = settings.value("history").toStringList();

        for (const QString &path : history) {
            int row = table->rowCount();
            table->insertRow(row);
            table->setItem(row, 0, new QTableWidgetItem(path));
        }

        layout->addWidget(table);

        connect(table, &QTableWidget::cellDoubleClicked, [this, table](int row){
            emit requestScan(table->item(row, 0)->text());
            accept();
        });
    }

signals:
    void requestScan(const QString& path);
};

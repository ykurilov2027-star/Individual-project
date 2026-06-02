#pragma once
#include <QDialog>
#include <QVBoxLayout>
#include <QLabel>
#include <QProgressBar>
#include <QMap>
#include "sweeperengine.h"

class StatsDialog : public QDialog {
    Q_OBJECT
public:
    explicit StatsDialog(SweeperEngine* engine, QWidget *parent = nullptr) : QDialog(parent) {
        setWindowTitle("Статистика використання");
        setMinimumSize(400, 300);
        setStyleSheet("QDialog { background: #1e1e2e; } QLabel { color: #cdd6f4; font-weight: bold; }");

        QVBoxLayout *mainLayout = new QVBoxLayout(this);
        QLabel *titleLabel = new QLabel("Розподіл простору:", this);
        mainLayout->addWidget(titleLabel);
        mainLayout->addSpacing(10);

        qint64 total = engine->totalSize();
        QMap<QString, qint64> stats;

        for (const auto& item : engine->currentItems()) {
            if (item.isDir) {
                stats["Папки"] += item.size;
            } else {
                stats[item.category] += item.size;
            }
        }

        if (stats.isEmpty()) {
            mainLayout->addWidget(new QLabel("Дані для аналізу відсутні.", this));
        } else {
            for (auto it = stats.begin(); it != stats.end(); ++it) {
                double percent = (total > 0) ? (static_cast<double>(it.value()) * 100.0 / total) : 0;

                QVBoxLayout *rowLayout = new QVBoxLayout();

                QString percentStr = (percent > 0 && percent < 0.1) ? "<0.1" : QString::number(percent, 'f', 1);
                QLabel *infoLabel = new QLabel(QString("%1: %2 (%3%)")
                                                   .arg(it.key())
                                                   .arg(SweeperEngine::formatSize(it.value()))
                                                   .arg(percentStr));

                QProgressBar *bar = new QProgressBar();
                bar->setRange(0, 1000);
                bar->setValue(static_cast<int>(percent * 10));
                bar->setFixedHeight(15);
                bar->setTextVisible(false);
                bar->setStyleSheet("QProgressBar { background: #313244; border: none; border-radius: 4px; }"
                                   "QProgressBar::chunk { background: #89b4fa; border-radius: 4px; }");

                rowLayout->addWidget(infoLabel);
                rowLayout->addWidget(bar);
                mainLayout->addLayout(rowLayout);
                mainLayout->addSpacing(15);
            }
        }
        mainLayout->addStretch();
    }
};

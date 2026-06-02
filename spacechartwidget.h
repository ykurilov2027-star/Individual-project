#ifndef SPACECHARTWIDGET_H
#define SPACECHARTWIDGET_H

#include <QWidget>
#include "sweeperengine.h"

class SpaceChartWidget : public QWidget {
    Q_OBJECT
private:
    const SweeperEngine* m_engine;
protected:
    void paintEvent(QPaintEvent* event) override;
public:
    explicit SpaceChartWidget(const SweeperEngine* engine, QWidget* parent = nullptr);
};

#endif

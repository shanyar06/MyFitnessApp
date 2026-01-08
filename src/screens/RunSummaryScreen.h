#pragma once
#include <QWidget>

class QLabel;
class QPushButton;

#include "../AppState.h"
#include "../MainWindow.h"
#include "../widgets/LineChart.h"

class RunSummaryScreen : public QWidget {
    Q_OBJECT
public:
    explicit RunSummaryScreen(AppState* state, QWidget* parent = nullptr);

public slots:
    void refresh();

signals:
    void requestNavigate(ScreenId id);
    void stateChanged();

private slots:
    void onSave();
    void onDiscard();
    void onShare();

private:
    void setupUi();
    QString fmtTime(int sec) const;

    AppState* state_ = nullptr;

    QLabel* header_ = nullptr;
    QLabel* subtitle_ = nullptr;

    QLabel* distance_ = nullptr;
    QLabel* duration_ = nullptr;
    QLabel* pace_ = nullptr;

    QLabel* chartPlaceholder_ = nullptr;

    QPushButton* backBtn_ = nullptr;
    QPushButton* discardBtn_ = nullptr;
    QPushButton* shareBtn_ = nullptr;
    QPushButton* saveBtn_ = nullptr;

    LineChart* hrChart_ = nullptr;
    LineChart* elevChart_ = nullptr;
};

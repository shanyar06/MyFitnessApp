#pragma once
#include <QWidget>

class QLabel;
class QPushButton;
class QTimer;

#include "../AppState.h"
#include "../MainWindow.h"

class RunTrackingScreen : public QWidget {
    Q_OBJECT
public:
    explicit RunTrackingScreen(AppState* state, QWidget* parent = nullptr);

public slots:
    void refresh();

signals:
    void requestNavigate(ScreenId id);
    void stateChanged();

private slots:
    void onTick();
    void onPauseResume();
    void onEndRun();

private:
    void setupUi();
    void updateUi();

    AppState* state_ = nullptr;

    QLabel* header_ = nullptr;
    QLabel* status_ = nullptr;
    QLabel* time_ = nullptr;
    QLabel* distance_ = nullptr;

    QPushButton* pauseBtn_ = nullptr;
    QPushButton* endBtn_ = nullptr;
    QPushButton* backBtn_ = nullptr;

    QTimer* timer_ = nullptr;
    bool paused_ = false;
};

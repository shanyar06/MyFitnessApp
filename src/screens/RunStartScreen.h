#pragma once
#include <QWidget>

class QLabel;
class QPushButton;
class QCheckBox;

#include "../AppState.h"
#include "../MainWindow.h"

class RunStartScreen : public QWidget {
    Q_OBJECT
public:
    explicit RunStartScreen(AppState* state, QWidget* parent = nullptr);

signals:
    void requestNavigate(ScreenId id);
    void stateChanged();

private:
    void setupUi();
    void updateUi();

    AppState* state_ = nullptr;

    QLabel* header_ = nullptr;
    QLabel* gpsStatus_ = nullptr;

    QCheckBox* gpsToggle_ = nullptr;  // simulates GPS readiness
    QPushButton* startBtn_ = nullptr; //disabled until gps ready
    QPushButton* backBtn_ = nullptr;
};

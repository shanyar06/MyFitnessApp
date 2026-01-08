#pragma once
#include <QWidget>

class QLabel;
class QPushButton;
class QListWidget;

#include "../AppState.h"
#include "../MainWindow.h" // for ScreenId

class HomeScreen : public QWidget {
    Q_OBJECT
public:
    explicit HomeScreen(AppState* state, QWidget* parent = nullptr);

public slots:
    void refresh();

signals:
    void requestNavigate(ScreenId id);
    void stateChanged();

private:
    void setupUi();

    AppState* state_ = nullptr;

    QLabel* header_ = nullptr;
    QLabel* subtitle_ = nullptr;
    QPushButton* startRunBtn_ = nullptr;
    QPushButton* addDummyRunBtn_ = nullptr;
    QListWidget* activityList_ = nullptr;
    QPushButton* strengthLogBtn_ = nullptr;
};

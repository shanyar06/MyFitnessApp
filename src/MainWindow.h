#pragma once
#include <QMainWindow>
#include <QStackedWidget>

#include "AppState.h"

class HomeScreen;
class RunStartScreen;
class StrengthLogScreen;
class RunTrackingScreen;
class RunSummaryScreen;

enum class ScreenId {
    Home = 0,
    RunStart = 1,
    StrengthLog = 2,
    RunTracking = 3,
    RunSummary = 4,
};

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void navigateTo(ScreenId id);

private:
    void setupUi();
    void wireSignals();

    QStackedWidget* stack_ = nullptr;

    AppState state_;

    HomeScreen* home_ = nullptr;
    RunStartScreen* runStart_ = nullptr;
    StrengthLogScreen* strengthLog_ = nullptr;
    RunTrackingScreen* runTracking_ = nullptr;
    RunSummaryScreen* runSummary_ = nullptr;
};

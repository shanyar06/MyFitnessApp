#include "MainWindow.h"

#include <QApplication>
#include <QToolBar>
#include <QAction>

#include "screens/HomeScreen.h"
#include "screens/RunStartScreen.h"
#include "screens/StrengthLogScreen.h"
#include "screens/RunTrackingScreen.h"
#include "screens/RunSummaryScreen.h"

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent) {
    setupUi();
    wireSignals();
    navigateTo(ScreenId::Home);
}

void MainWindow::setupUi() {
    setWindowTitle("MyFitnessApp (Prototype)");
    resize(980, 640);

    stack_ = new QStackedWidget(this);
    setCentralWidget(stack_);

    home_ = new HomeScreen(&state_, this);
    runStart_ = new RunStartScreen(&state_, this);
    strengthLog_ = new StrengthLogScreen(&state_, this);
    runTracking_ = new RunTrackingScreen(&state_, this);
    runSummary_ = new RunSummaryScreen(&state_, this);

    stack_->addWidget(home_);      //index 0
    stack_->addWidget(runStart_);  //index 1
    stack_->addWidget(strengthLog_); //index 2
    stack_->addWidget(runTracking_); //index 3
    stack_->addWidget(runSummary_); //index 4

    //quick demo
    auto* tb = addToolBar("Demo");
    tb->setMovable(false);

    auto* homeAction = new QAction("Home", this);
    auto* startRunAction = new QAction("Start Run", this);
    auto* strengthAction = new QAction("Strength Log", this);

    tb->addAction(homeAction);
    tb->addAction(startRunAction);
    tb->addAction(strengthAction);

    connect(homeAction, &QAction::triggered, this, [this] { navigateTo(ScreenId::Home); });
    connect(startRunAction, &QAction::triggered, this, [this] { navigateTo(ScreenId::RunStart); });
    connect(strengthAction, &QAction::triggered, this, [this] { navigateTo(ScreenId::StrengthLog); });
}

void MainWindow::wireSignals() {
    connect(home_, &HomeScreen::requestNavigate, this, &MainWindow::navigateTo);
    connect(runStart_, &RunStartScreen::requestNavigate, this, &MainWindow::navigateTo);

    connect(runStart_, &RunStartScreen::stateChanged, home_, &HomeScreen::refresh);
    connect(home_, &HomeScreen::stateChanged, home_, &HomeScreen::refresh);

    //wire signal for strengthLog
    connect(strengthLog_, &StrengthLogScreen::requestNavigate, this, &MainWindow::navigateTo);
    connect(strengthLog_, &StrengthLogScreen::stateChanged, home_, &HomeScreen::refresh);

    //wire signal for runTracking
    connect(runTracking_, &RunTrackingScreen::requestNavigate, this, &MainWindow::navigateTo);
    connect(runTracking_, &RunTrackingScreen::stateChanged, home_, &HomeScreen::refresh);

    //wire signal for runSummary
    connect(runSummary_, &RunSummaryScreen::requestNavigate, this, &MainWindow::navigateTo);
    connect(runSummary_, &RunSummaryScreen::stateChanged, home_, &HomeScreen::refresh);
}

void MainWindow::navigateTo(ScreenId id) {
    stack_->setCurrentIndex(static_cast<int>(id));
    if (id == ScreenId::RunTracking && runTracking_) {
        runTracking_->refresh();
    }
    if (id == ScreenId::RunSummary && runSummary_) {
        runSummary_->refresh();
    }
}

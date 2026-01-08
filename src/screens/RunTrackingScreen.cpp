#include "RunTrackingScreen.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QTimer>
#include <QMessageBox>
#include <QDate>

static QString fmtTime(int sec) {
    const int m = sec / 60;
    const int s = sec % 60;
    return QString("%1:%2").arg(m).arg(s, 2, 10, QChar('0'));
}

RunTrackingScreen::RunTrackingScreen(AppState* state, QWidget* parent)
    : QWidget(parent), state_(state) {
    setupUi();

    timer_ = new QTimer(this);
    timer_->setInterval(1000);
    connect(timer_, &QTimer::timeout, this, &RunTrackingScreen::onTick);

    updateUi();
}

void RunTrackingScreen::refresh() {
    updateUi();
}

void RunTrackingScreen::setupUi() {
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(24, 24, 24, 24);
    root->setSpacing(14);

    header_ = new QLabel("Run Tracking", this);
    QFont hf = header_->font();
    hf.setPointSize(18);
    hf.setBold(true);
    header_->setFont(hf);

    status_ = new QLabel(this);
    time_ = new QLabel(this);
    distance_ = new QLabel(this);

    QFont big = time_->font();
    big.setPointSize(16);
    big.setBold(true);
    time_->setFont(big);

    distance_->setStyleSheet("color: #ddd;");
    status_->setStyleSheet("color: #666;");

    root->addWidget(header_);
    root->addWidget(status_);
    root->addWidget(time_);
    root->addWidget(distance_);
    root->addStretch(1);

    auto* row = new QHBoxLayout();
    backBtn_ = new QPushButton("Back", this);
    pauseBtn_ = new QPushButton("Pause", this);
    endBtn_ = new QPushButton("End Run", this);

    pauseBtn_->setMinimumHeight(40);
    endBtn_->setMinimumHeight(40);

    row->addWidget(backBtn_);
    row->addStretch(1);
    row->addWidget(pauseBtn_);
    row->addWidget(endBtn_);
    root->addLayout(row);

    connect(backBtn_, &QPushButton::clicked, this, [this] {
        //prevent accidental leaving mid-run
        if (state_->runInProgress) {
            const auto res = QMessageBox::question(
                this, "Leave run?",
                "A run is in progress. Are you sure you want to leave this screen?",
                QMessageBox::Yes | QMessageBox::No
            );
            if (res == QMessageBox::No) return;
        }
        emit requestNavigate(ScreenId::Home);
    });

    connect(pauseBtn_, &QPushButton::clicked, this, &RunTrackingScreen::onPauseResume);
    connect(endBtn_, &QPushButton::clicked, this, &RunTrackingScreen::onEndRun);
}

void RunTrackingScreen::updateUi() {
    if (!state_->runInProgress) {
        status_->setText("Status: Not running (start a run first).");
        time_->setText("0:00");
        distance_->setText("Distance: 0.0 km");
        pauseBtn_->setEnabled(false);
        endBtn_->setEnabled(false);
        paused_ = false;
        pauseBtn_->setText("Pause");
        if (timer_->isActive()) timer_->stop();
        return;
    }

    status_->setText(paused_ ? "Status: Paused" : "Status: Running");
    time_->setText(fmtTime(state_->currentRunElapsedSec));
    distance_->setText(QString("Distance: %1 km").arg(state_->currentRunDistanceKm, 0, 'f', 2));

    pauseBtn_->setEnabled(true);
    endBtn_->setEnabled(true);
    pauseBtn_->setText(paused_ ? "Resume" : "Pause");

    if (!paused_ && !timer_->isActive()) timer_->start();
    if (paused_ && timer_->isActive()) timer_->stop();
}

void RunTrackingScreen::onTick() {
    if (!state_->runInProgress || paused_) return;

    state_->currentRunElapsedSec += 1;

    //dummy distance
    state_->currentRunDistanceKm += 0.003;

    updateUi();
}

void RunTrackingScreen::onPauseResume() {
    if (!state_->runInProgress) return;
    paused_ = !paused_;
    updateUi();
}

void RunTrackingScreen::onEndRun() {
    if (!state_->runInProgress) return;

    const auto res = QMessageBox::question(
        this, "End run?",
        "Are you sure you want to end this run? This will save a run summary.",
        QMessageBox::Yes | QMessageBox::No
    );
    if (res == QMessageBox::No) return;

    //save to runs
    RunRecord r;
    r.dateIso = QDate::currentDate().toString(Qt::ISODate);
    r.distanceKm = state_->currentRunDistanceKm;
    r.durationSec = state_->currentRunElapsedSec;
    r.avgPaceMinPerKm = (r.distanceKm > 0.0001) ? (r.durationSec / 60.0) / r.distanceKm : 0.0;

    //state_->runs.push_back(r);
    state_->pendingRun = r;
    state_-> hasPendingRun = true;

    //reset in-progress
    state_->runInProgress = false;
    state_->currentRunElapsedSec = 0;
    state_->currentRunDistanceKm = 0.0;
    paused_ = false;
    if (timer_->isActive()) timer_->stop();

    emit stateChanged();

    //QMessageBox::information(this, "Run saved", "Your run has been saved (prototype).");
    emit requestNavigate(ScreenId::RunSummary);
}

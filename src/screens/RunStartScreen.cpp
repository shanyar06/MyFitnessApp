#include "RunStartScreen.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QCheckBox>
#include <QMessageBox>

RunStartScreen::RunStartScreen(AppState* state, QWidget* parent)
    : QWidget(parent), state_(state) {
    setupUi();
    updateUi();
}

void RunStartScreen::setupUi() {
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(24, 24, 24, 24);
    root->setSpacing(16);

    header_ = new QLabel("Start Run", this);
    QFont hf = header_->font();
    hf.setPointSize(18);
    hf.setBold(true);
    header_->setFont(hf);

    gpsStatus_ = new QLabel(this);

    gpsToggle_ = new QCheckBox("Simulate GPS Ready", this);
    gpsToggle_->setChecked(false);

    startBtn_ = new QPushButton("Start", this);
    startBtn_->setMinimumHeight(44);

    backBtn_ = new QPushButton("Back to Home", this);

    root->addWidget(header_);
    root->addWidget(gpsStatus_);
    root->addWidget(gpsToggle_);
    root->addStretch(1);

    auto* row = new QHBoxLayout();
    row->addWidget(backBtn_);
    row->addStretch(1);
    row->addWidget(startBtn_);
    root->addLayout(row);

    connect(gpsToggle_, &QCheckBox::toggled, this, [this](bool checked) {
        state_->gpsReady = checked;
        updateUi();
    });

    connect(backBtn_, &QPushButton::clicked, this, [this] {
        emit requestNavigate(ScreenId::Home);
    });

    connect(startBtn_, &QPushButton::clicked, this, [this] {
        if (!state_->gpsReady) {
            QMessageBox::warning(this, "GPS not ready",
                                 "GPS is not ready yet. Please wait until GPS is ready before starting.");
            return;
        }

        state_->runInProgress = true;
        state_->currentRunElapsedSec = 0;
        state_->currentRunDistanceKm = 0.0;

        emit stateChanged();
        emit requestNavigate(ScreenId::RunTracking);
    });
}

void RunStartScreen::updateUi() {
    if (state_->gpsReady) {
        gpsStatus_->setText("GPS Status: Ready ✅");
        gpsStatus_->setStyleSheet("color: #1a7f37;");
        startBtn_->setEnabled(true);
    } else {
        gpsStatus_->setText("GPS Status: Searching…");
        gpsStatus_->setStyleSheet("color: #a15c00;");
        startBtn_->setEnabled(false); // key robustness behavior
    }
}

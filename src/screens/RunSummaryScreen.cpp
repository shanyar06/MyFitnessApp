#include "RunSummaryScreen.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>

RunSummaryScreen::RunSummaryScreen(AppState* state, QWidget* parent)
    : QWidget(parent), state_(state) {
    setupUi();
    refresh();
}

void RunSummaryScreen::setupUi() {
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(24, 24, 24, 24);
    root->setSpacing(14);

    header_ = new QLabel("Run Summary", this);
    QFont hf = header_->font();
    hf.setPointSize(18);
    hf.setBold(true);
    header_->setFont(hf);

    subtitle_ = new QLabel("Review your run before saving.", this);
    subtitle_->setStyleSheet("color: #666;");

    root->addWidget(header_);
    root->addWidget(subtitle_);

    distance_ = new QLabel(this);
    duration_ = new QLabel(this);
    pace_ = new QLabel(this);

    QFont stat = distance_->font();
    stat.setPointSize(14);
    stat.setBold(true);
    distance_->setFont(stat);

    root->addWidget(distance_);
    root->addWidget(duration_);
    root->addWidget(pace_);

    // // Placeholder “chart”
    // chartPlaceholder_ = new QLabel(this);
    // chartPlaceholder_->setText("Pace over time (placeholder chart)\n\n[Chart not implemented in prototype]");
    // chartPlaceholder_->setAlignment(Qt::AlignCenter);
    // chartPlaceholder_->setMinimumHeight(220);
    // chartPlaceholder_->setStyleSheet(
    //     "border: 1px solid #444; border-radius: 8px; color: #aaa; background: #1e1e1e;"
    // );
    // root->addWidget(chartPlaceholder_);

    // root->addStretch(1);

    hrChart_ = new LineChart(this);
    hrChart_->setTitle("Heart Rate Trend (prototype)");

    elevChart_ = new LineChart(this);
    elevChart_->setTitle("Elevation Profile (prototype)");

    root->addWidget(hrChart_);
    root->addWidget(elevChart_);


    //buttons row
    auto* row = new QHBoxLayout();
    backBtn_ = new QPushButton("Back", this);
    discardBtn_ = new QPushButton("Discard", this);
    shareBtn_ = new QPushButton("Share (Stub)", this);
    saveBtn_ = new QPushButton("Save & Return Home", this);

    saveBtn_->setMinimumHeight(40);

    row->addWidget(backBtn_);
    row->addWidget(discardBtn_);
    row->addStretch(1);
    row->addWidget(shareBtn_);
    row->addWidget(saveBtn_);

    root->addLayout(row);

    connect(backBtn_, &QPushButton::clicked, this, [this] {
        emit requestNavigate(ScreenId::Home);
    });

    connect(discardBtn_, &QPushButton::clicked, this, &RunSummaryScreen::onDiscard);
    connect(shareBtn_, &QPushButton::clicked, this, &RunSummaryScreen::onShare);
    connect(saveBtn_, &QPushButton::clicked, this, &RunSummaryScreen::onSave);
}

QString RunSummaryScreen::fmtTime(int sec) const {
    const int m = sec / 60;
    const int s = sec % 60;
    return QString("%1:%2").arg(m).arg(s, 2, 10, QChar('0'));
}

void RunSummaryScreen::refresh() {
    if (!state_->hasPendingRun) {
        distance_->setText("No run to summarize.");
        duration_->setText("");
        pace_->setText("");
        saveBtn_->setEnabled(false);
        discardBtn_->setEnabled(false);
        shareBtn_->setEnabled(false);
        return;
    }

    const auto& r = state_->pendingRun;
    distance_->setText(QString("Distance: %1 km").arg(r.distanceKm, 0, 'f', 2));
    duration_->setText(QString("Duration: %1").arg(fmtTime(r.durationSec)));
    pace_->setText(QString("Avg pace: %1 min/km").arg(r.avgPaceMinPerKm, 0, 'f', 2));

    saveBtn_->setEnabled(true);
    discardBtn_->setEnabled(true);
    shareBtn_->setEnabled(true);

    //prototype chart data (stub). In a full system this comes from sensor history.
    hrChart_->setSeries({142, 144, 145, 147, 149, 151, 150, 152, 148, 147});
    elevChart_->setSeries({0, 1, 3, 6, 8, 10, 9, 7, 6, 5});
}

void RunSummaryScreen::onSave() {
    if (!state_->hasPendingRun) return;

    //save to history
    state_->runs.push_back(state_->pendingRun);
    state_->hasPendingRun = false;

    emit stateChanged();

    QMessageBox::information(this, "Saved", "Run saved successfully (prototype).");
    emit requestNavigate(ScreenId::Home);
}

void RunSummaryScreen::onDiscard() {
    if (!state_->hasPendingRun) return;

    const auto res = QMessageBox::question(
        this, "Discard run?",
        "Are you sure you want to discard this run? This cannot be undone in the prototype.",
        QMessageBox::Yes | QMessageBox::No
    );
    if (res == QMessageBox::No) return;

    state_->hasPendingRun = false;
    emit stateChanged();

    QMessageBox::information(this, "Discarded", "Run discarded.");
    emit requestNavigate(ScreenId::Home);
}

void RunSummaryScreen::onShare() {
    if (!state_->hasPendingRun) return;

    QMessageBox::information(
        this, "Share (Stub)",
        "Prototype stub: sharing is not implemented.\nIn a full system, this would export a summary image/link."
    );
}
